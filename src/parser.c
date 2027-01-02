#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "dtype.h"
#include "ir.h"
#include "ir_debug.h"
#include "parser.h"
#include "scanner.h"
#include "symbol_table.h"
#include "token.h"

#define rbuf_size 8
#define rbuf_is_full ((rbuf_head + 1) % rbuf_size == rbuf_tail)
#define rbuf_is_empty (rbuf_head == rbuf_tail)

static struct token rbuf[rbuf_size];
static int rbuf_head;
static int rbuf_tail;

static struct ir_ins *ins_arr;
static size_t ins_arr_len;
static size_t ins_arr_cap;

static struct ir_fn *fn_arr;
static size_t fn_arr_len;
static size_t fn_arr_cap;

static struct symbol *local_arr;
static size_t local_arr_len;
static size_t local_arr_cap;

static void get_stmt(void);

static void buffer_next_token(void)
{
	assert(!rbuf_is_full);

	rbuf[rbuf_head] = get_token();
	rbuf_head = (rbuf_head + 1) % rbuf_size;
}

static struct token peek(void)
{
	if (rbuf_is_empty) {
		buffer_next_token();
	}

	return rbuf[rbuf_tail];
}

static struct token advance(void)
{
	if (rbuf_is_empty) {
		buffer_next_token();
	}

	struct token t = rbuf[rbuf_tail];
	rbuf_tail = (rbuf_tail + 1) % rbuf_size;
	return t;
}

static bool check(enum token_type type)
{
	return peek().type == type;
}

static bool match(enum token_type type)
{
	if (check(type)) {
		advance();
		return true;
	}

	return false;
}

static struct token consume(enum token_type type)
{
	struct token t = peek();

	if (t.type == type) {
		return advance();
	}

	fprintf(
		stderr, "%d: expected %s, found %s\n",
		t.line, get_token_type_str(type), get_token_type_str(t.type)
	);
	exit(1);
}

static void emit(struct ir_ins ins)
{
	if (ins_arr_len == ins_arr_cap) {
		ins_arr_cap *= 2;
		ins_arr = realloc(ins_arr, sizeof(*ins_arr) * ins_arr_cap);
	}

	ins_arr[ins_arr_len++] = ins;
}

static void emit_fn(struct ir_fn fn)
{
	if (fn_arr_len == fn_arr_cap) {
		fn_arr_cap *= 2;
		fn_arr = realloc(fn_arr, sizeof(*fn_arr) * fn_arr_cap);
	}

	fn_arr[fn_arr_len++] = fn;
}

static void add_local(struct symbol s)
{
	if (local_arr_len == local_arr_cap) {
		local_arr_cap *= 2;
		local_arr = realloc(
			local_arr,
			sizeof(*local_arr) * local_arr_cap
		);
	}

	local_arr[local_arr_len++] = s;
}

static struct dtype *get_dtype(void)
{
	switch (peek().type) {
	case token_ulong:
		consume(token_ulong);
		return new_dtype_ulong();
	default:
		fprintf(
			stderr, "%d: expected type, found %s\n",
			peek().line, get_token_type_str(peek().type)
		);
		exit(1);
	}
}

static struct dtype *get_primary_number(void)
{
	struct token number = consume(token_number);

	char *buf = malloc(number.len + 1);
	sprintf(buf, "%.*s", number.len, number.lexeme);
	uint64_t value = strtoull(buf, NULL, 10);

	struct ir_imm imm = new_ir_imm_ulong(value);
	emit(new_ir_push_imm(imm));

	return new_dtype_ulong();
}

static struct dtype *get_primary_bool(void)
{
	struct ir_imm imm;

	switch (advance().type) {
	case token_true: imm = new_ir_imm_bool(true); break;
	case token_false: imm = new_ir_imm_bool(false); break;
	default: abort();
	}

	emit(new_ir_push_imm(imm));

	return new_dtype_bool();
}

static struct dtype *get_primary_name(void)
{
	struct token id = consume(token_identifier);

	if (st_get_depth(id) == -1) {
		fprintf(
			stderr, "%d: symbol '%.*s' does not exist\n",
			id.line,
			id.len, id.lexeme
		);
		exit(1);
	}

	struct symbol symbol = st_get(id);
	emit(new_ir_push_vref(new_ir_vref(symbol.uid)));
	return symbol.dtype;
}

static struct dtype *get_primary(void)
{
	switch (peek().type) {
	case token_number: return get_primary_number();
	case token_true: return get_primary_bool();
	case token_false: return get_primary_bool();
	case token_identifier: return get_primary_name();
	default:
		fprintf(
			stderr, "%d: expected expression, found %s\n",
			peek().line, get_token_type_str(peek().type)
		);
		exit(1);
	}
}

static struct dtype *get_product(void)
{
	struct dtype *ltype = get_primary();

	while (check(token_star)) {
		struct token token = consume(token_star);

		struct dtype *rtype = get_primary();

		if (ltype->type != dtype_ulong || rtype->type != dtype_ulong) {
			fprintf(
				stderr,
				"%d: arg to product must be of type ulong\n",
				token.line
			);
			exit(1);
		}

		emit(new_ir_mul());
		ltype = new_dtype_ulong();
	}

	return ltype;
}

static struct dtype *get_sum(void)
{
	struct dtype *ltype = get_product();

	while (check(token_plus)) {
		struct token token = consume(token_plus);

		struct dtype *rtype = get_product();

		if (ltype->type != dtype_ulong || rtype->type != dtype_ulong) {
			fprintf(
				stderr,
				"%d: argument to addition must "
				"be of type ulong\n",
				token.line
			);
			exit(1);
		}

		emit(new_ir_add());
		ltype = new_dtype_ulong();
	}

	return ltype;
}

static struct dtype *get_and(void)
{
	struct dtype *lt = get_sum();

	while (check(token_and_and)) {
		struct ir_ins true_label = new_ir_label();
		struct ir_ins exit_label = new_ir_label();

		struct token token = consume(token_and_and);

		emit(new_ir_not());
		emit(new_ir_jmpif(true_label));
		struct dtype *rt = get_sum();
		emit(new_ir_not());
		emit(new_ir_jmpif(true_label));
		emit(new_ir_push_imm(new_ir_imm_bool(true)));
		emit(new_ir_jmp(exit_label));
		emit(true_label);
		emit(new_ir_push_imm(new_ir_imm_bool(false)));
		emit(exit_label);

		if (lt->type != dtype_bool || rt->type != dtype_bool) {
			fprintf(
				stderr, "%d: argument to and must be bool\n",
				token.line
			);
			exit(1);
		}

		lt = new_dtype_bool();
	}

	return lt;
}

static struct dtype *get_or(void)
{
	struct dtype *lt = get_and();

	while (check(token_pipe_pipe)) {
		struct ir_ins true_label = new_ir_label();
		struct ir_ins exit_label = new_ir_label();

		struct token token = consume(token_pipe_pipe);

		emit(new_ir_jmpif(true_label));
		struct dtype *rt = get_and();
		emit(new_ir_jmpif(true_label));
		emit(new_ir_push_imm(new_ir_imm_bool(false)));
		emit(new_ir_jmp(exit_label));
		emit(true_label);
		emit(new_ir_push_imm(new_ir_imm_bool(true)));
		emit(exit_label);

		if (lt->type != dtype_bool || rt->type != dtype_bool) {
			fprintf(
				stderr, "%d: argument to or must be bool\n",
				token.line
			);
			exit(1);
		}

		lt = new_dtype_bool();
	}

	return lt;
}

static struct dtype *get_expr(void)
{
	return get_or();
}

static void get_expstm(void)
{
	get_expr();
	consume(token_semicolon);

	emit(new_ir_pop());
}

static void get_while(void)
{
	struct ir_ins loop_label = new_ir_label();
	struct ir_ins exit_label = new_ir_label();

	struct token key_tok = consume(token_while);
	consume(token_lparen);

	emit(loop_label);
	struct dtype *condition_type = get_expr();
	emit(new_ir_not());
	emit(new_ir_jmpif(exit_label));

	consume(token_rparen);

	get_stmt();
	emit(new_ir_jmp(loop_label));
	emit(exit_label);

	if (condition_type->type != dtype_bool) {
		fprintf(
			stderr, "%d: condition to while must be a bool\n",
			key_tok.line
		);
		exit(1);
	}
}

static void get_if(void)
{
	struct ir_ins else_label = new_ir_label();
	struct ir_ins exit_label = new_ir_label();

	struct token ktok = consume(token_if);
	consume(token_lparen);
	struct dtype *ctype = get_expr();
	emit(new_ir_not());
	emit(new_ir_jmpif(else_label));
	consume(token_rparen);
	get_stmt();
	if (match(token_else)) {
		emit(new_ir_jmp(exit_label));
		emit(else_label);
		get_stmt();
		emit(exit_label);
	} else {
		emit(else_label);
	}

	if (ctype->type != dtype_bool) {
		fprintf(
			stderr, "%d: condition to if must be bool\n",
			ktok.line
		);
		exit(1);
	}
}

static void get_block(void)
{
	consume(token_lbrace);
	st_open_scope();

	while (!check(token_rbrace)) {
		get_stmt();
	}

	st_close_scope();
	consume(token_rbrace);
}

static void get_var(void)
{
	consume(token_var);
	struct token id = consume(token_identifier);
	struct dtype *type = get_dtype();
	consume(token_semicolon);

	if (st_get_depth(id) == 0) {
		fprintf(
			stderr, "%d: redeclaration of symbol '%.*s'\n",
			id.line,
			id.len, id.lexeme
		);
		exit(1);
	}
	st_add(id, type);

	struct symbol symbol = st_get(id);
	add_local(symbol);
}

static void get_stmt(void)
{
	switch (peek().type) {
	case token_while: get_while(); break;
	case token_if: get_if(); break;
	case token_lbrace: get_block(); break;
	case token_var: get_var(); break;
	default: get_expstm(); break;
	}
}

static void get_fn(void)
{
	ins_arr_len = 0;
	ins_arr_cap = 1;
	ins_arr = malloc(sizeof(*ins_arr) * ins_arr_cap);

	local_arr_len = 0;
	local_arr_cap = 1;
	local_arr = malloc(sizeof(*local_arr) * local_arr_cap);

	consume(token_fn);
	struct token id_tok = consume(token_identifier);

	if (st_get_depth(id_tok) == 0) {
		fprintf(
			stderr, "%d: "
			"symbol '%.*s' already declared in immediate scope\n",
			id_tok.line,
			id_tok.len, id_tok.lexeme
		);
		exit(1);
	}

	// We do a builder first so that we can figure out what the function
	// signature is. Then we can put the function in the symbol table, open
	// the scope, and add parameters to the symbol table.
	size_t p_builder_arr_len = 0;
	size_t p_builder_arr_cap = 1;
	struct dtype **p_builder_arr_type =
		malloc(sizeof(*p_builder_arr_type) * p_builder_arr_cap);
	struct token *p_builder_arr_id =
		malloc(sizeof(*p_builder_arr_id) * p_builder_arr_cap);

	consume(token_lparen);
	if (!check(token_rparen)) do {
		struct token param_id = consume(token_identifier);
		struct dtype *param_type = get_dtype();

		if (p_builder_arr_len == p_builder_arr_cap) {
			p_builder_arr_cap *= 2;

			p_builder_arr_type = realloc(
				p_builder_arr_type,
				sizeof(*p_builder_arr_type) * p_builder_arr_cap
			);
			p_builder_arr_id = realloc(
				p_builder_arr_id,
				sizeof(*p_builder_arr_id) * p_builder_arr_cap
			);
		}

		p_builder_arr_type[p_builder_arr_len] = param_type;
		p_builder_arr_id[p_builder_arr_len] = param_id;
		p_builder_arr_len++;
	} while (match(token_comma));
	consume(token_rparen);

	struct dtype *return_type = get_dtype();
	struct dtype *dtype = new_dtype_fn(
		p_builder_arr_type, p_builder_arr_len,
		return_type
	);

	st_add(id_tok, dtype);
	st_open_scope();

	struct symbol *param_arr =
		malloc(sizeof(*param_arr) * p_builder_arr_len);

	for (size_t i = 0; i < p_builder_arr_len; i++) {
		struct token param_id = p_builder_arr_id[i];
		struct dtype *param_type = p_builder_arr_type[i];

		if (st_get_depth(p_builder_arr_id[i]) == 0) {
			fprintf(
				stderr, "%d: redeclaration of '%.*s'\n",
				param_id.line,
				param_id.len, param_id.lexeme
			);
			exit(1);
		}

		st_add(param_id, param_type);
		param_arr[i] = st_get(param_id);
	}

	get_block();
	st_close_scope();

	emit_fn(new_ir_fn(
		ins_arr, ins_arr_len,
		id_tok,
		local_arr, local_arr_len,
		param_arr, p_builder_arr_len,
		dtype
	));
}

struct ir parse(void)
{
	fn_arr_len = 0;
	fn_arr_cap = 1;
	fn_arr = malloc(sizeof(*fn_arr) * fn_arr_cap);

	st_open_scope();

	while (!check(token_eof)) {
		get_fn();
	}

	st_close_scope();

	struct ir ir = new_ir(fn_arr, fn_arr_len);
	debug_ir(ir);
	return ir;
}

void init_parser(void)
{
	rbuf_head = 0;
	rbuf_tail = 0;
}
