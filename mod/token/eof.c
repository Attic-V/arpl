#include "token_internal.h"

#include <stdlib.h>
#include <string.h>

struct eof {
	struct token_token base;
};

static struct token_token *copy (struct token_token *self)
{
	(void)self;
	return token_createEof();
}

static void destroy (struct token_token *self)
{
	free(self);
}

static char *format (struct token_token *self)
{
	(void)self;
	return strdup("eof");
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

struct token_token *token_createEof (void)
{
	struct eof *this = malloc(sizeof(struct eof));
	this->base.vtable = &vtable;
	return (struct token_token *)this;
}

bool token_isEof (struct token_token *token)
{
	return token->vtable == &vtable;
}
