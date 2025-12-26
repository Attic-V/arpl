#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct unexpectedToken {
	struct cst_cst base;
	struct token_token *token;
};

static void destroy (struct cst_cst *self)
{
	struct unexpectedToken *this = (struct unexpectedToken *)self;
	token_destroy(this->token);
	free(this);
}

static char *format (struct cst_cst *self)
{
	struct unexpectedToken *this = (struct unexpectedToken *)self;

	char *format = "unexpected token: %s";
	char *tokenFormat = token_format(this->token);

	int len = snprintf(NULL, 0, format, tokenFormat);

	char *buf = malloc(len + 1);
	sprintf(buf, format, tokenFormat);

	free(tokenFormat);
	return buf;
}

static struct vtable vtable = {
	.destroy = destroy,
	.format = format,
};

struct cst_cst *cst_createUnexpectedToken (struct token_token *token)
{
	struct unexpectedToken *this = malloc(sizeof(struct unexpectedToken));
	this->base.vtable = &vtable;
	this->token = token;
	return (struct cst_cst *)this;
}
