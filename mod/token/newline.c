#include "token_internal.h"

#include <stdlib.h>
#include <string.h>

struct newline {
	struct token_token base;
};

static struct token_token *copy (struct token_token *self)
{
	(void)self;
	return token_createNewline();
}

static void destroy (struct token_token *self)
{
	free(self);
}

static char *format (struct token_token *self)
{
	(void)self;
	return strdup("newline");
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

struct token_token *token_createNewline (void)
{
	struct newline *this = malloc(sizeof(struct newline));
	this->base.vtable = &vtable;
	return (struct token_token *)this;
}

bool token_isNewline (struct token_token *token)
{
	return token->vtable == &vtable;
}
