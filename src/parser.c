#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "ir.h"
#include "ir_debug.h"
#include "parser.h"
#include "scanner.h"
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

static void get_primary_number(void)
{
	struct token number = consume(token_number);

	char *buf = malloc(number.len + 1);
	sprintf(buf, "%.*s", number.len, number.lexeme);
	uint64_t value = strtoull(buf, NULL, 10);

	struct ir_imm imm = new_ir_imm_ulong(value);
	struct ir_ins ins = new_ir_push(imm);

	emit(ins);
}

static void get_primary_bool(void)
{
	struct ir_imm imm;

	switch (advance().type) {
	case token_true: imm = new_ir_imm_bool(true); break;
	case token_false: imm = new_ir_imm_bool(false); break;
	default: abort();
	}

	emit(new_ir_push(imm));
}

static void get_primary(void)
{
	switch (peek().type) {
	case token_number: get_primary_number(); break;
	case token_true: get_primary_bool(); break;
	case token_false: get_primary_bool(); break;
	default:
		fprintf(
			stderr, "%d: expected expression, found %s\n",
			peek().line, get_token_type_str(peek().type)
		);
		exit(1);
	}
}

static void get_sum(void)
{
	get_primary();

	while (match(token_plus)) {
		get_primary();
		emit(new_ir_add());
	}
}

struct ir parse(void)
{
	ins_arr_len = 0;
	ins_arr_cap = 1;
	ins_arr = malloc(sizeof(*ins_arr) * ins_arr_cap);

	get_sum();

	struct ir ir = new_ir(ins_arr, ins_arr_len);
	debug_ir(ir);
	return ir;
}

void init_parser(void)
{
	rbuf_head = 0;
	rbuf_tail = 0;
}
