#include "internal.h"

#include <stdlib.h>
#include <stdio.h>

struct unexpected {
	struct token_token base;
	char c;
};

static struct token_token *copy (struct token_token *self)
{
	struct unexpected *this = (struct unexpected *)self;
	return token_createUnexpected(this->c);
}

static void destroy (struct token_token *self)
{
	free(self);
}

static char *format (struct token_token *self)
{
	struct unexpected *this = (struct unexpected *)self;

	char *format = "unexpected '%c'";
	int len = snprintf(NULL, 0, format, this->c);

	char *buf = malloc(len + 1);
	sprintf(buf, format, this->c);

	return buf;
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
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
