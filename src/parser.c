#include <assert.h>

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

void init_parser(void)
{
	rbuf_head = 0;
	rbuf_tail = 0;
}

void parse(void)
{
	while (peek().type != token_eof) {
		advance();
	}
}
