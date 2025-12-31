#include "token_internal.h"

#include <stdio.h>
#include <stdlib.h>

struct number {
	struct token_token base;
	int value;
};

static struct token_token *copy (struct token_token *self)
{
	struct number *this = (struct number *)self;
	return token_createNumber(this->value);
}

static void destroy (struct token_token *self)
{
	free(self);
}

static char *format (struct token_token *self)
{
	struct number *this = (struct number *)self;

	char *format = "number %d";
	int len = snprintf(NULL, 0, format, this->value);

	char *buf = malloc(len + 1);
	sprintf(buf, format, this->value);

	return buf;
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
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
