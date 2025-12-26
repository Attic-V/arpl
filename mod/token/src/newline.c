#include "internal.h"

#include <stdlib.h>

struct newline {
	struct token_token base;
};

static void destroy (struct token_token *self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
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
