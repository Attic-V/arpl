#include <assert.h>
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

static struct ir_fn get_decl(void)
{
	consume(token_fn);
	struct token id = consume(token_identifier);
	consume(token_lparen);
	consume(token_rparen);
	consume(token_ulong);
	consume(token_lbrace);
	consume(token_return);
	consume(token_number);
	consume(token_semicolon);
	consume(token_rbrace);

	return new_ir_fn(id);
}

struct ir parse(void)
{
	size_t len = 0;
	size_t cap = 1;
	struct ir_fn *fns = malloc(sizeof(*fns) * cap);

	while (peek().type != token_eof) {
		struct ir_fn fn = get_decl();

		if (len == cap) {
			fns = realloc(fns, sizeof(*fns) * (cap *= 2));
		}

		fns[len++] = fn;
	}

	struct ir ir = new_ir(len, fns);
	debug_ir(ir);
	return ir;
}

void init_parser(void)
{
	rbuf_head = 0;
	rbuf_tail = 0;
}
