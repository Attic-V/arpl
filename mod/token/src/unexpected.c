#include "internal.h"

#include <stdlib.h>

struct unexpected {
	struct token_token base;
	char c;
};

static void destroy (struct token_token *self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

struct token_token *token_createUnexpected (char c)
{
	struct unexpected *this = malloc(sizeof(struct unexpected));
	this->base.vtable = &vtable;
	this->c = c;
	return (struct token_token *)this;
}

bool token_isUnexpected (struct token_token *token)
{
	return token->vtable == &vtable;
}

char token_getUnexpectedC (struct token_token *token)
{
	return ((struct unexpected *)token)->c;
}
