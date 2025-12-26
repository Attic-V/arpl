#include "internal.h"

#include <stdlib.h>

struct number {
	struct token_token base;
	int value;
};

static void destroy (struct token_token *self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

struct token_token *token_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct token_token *)this;
}

bool token_isNumber (struct token_token *token)
{
	return token->vtable == &vtable;
}

int token_getNumberValue (struct token_token *token)
{
	return ((struct number *)token)->value;
}
