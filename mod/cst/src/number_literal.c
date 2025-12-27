#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct numberLiteral {
	struct cst_cst base;
	struct token_token *token;
};

static struct cst_cst *copy (struct cst_cst *self)
{
	struct numberLiteral *this = (struct numberLiteral *)self;
	struct token_token *token = token_copy(this->token);
	return cst_createNumberLiteral(token);
}

static void destroy (struct cst_cst *self)
{
	struct numberLiteral *this = (struct numberLiteral *)self;
	token_destroy(this->token);
	free(this);
}

static char *format (struct cst_cst *self)
{
	struct numberLiteral *this = (struct numberLiteral *)self;
	char *format = "number literal: %s";

	char *tokenFormat = token_format(this->token);
	int len = snprintf(NULL, 0, format, tokenFormat);

	char *buf = malloc(len + 1);
	sprintf(buf, format, tokenFormat);

	free(tokenFormat);
	return buf;
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

struct cst_cst *cst_createNumberLiteral (struct token_token *token)
{
	struct numberLiteral *this = malloc(sizeof(struct numberLiteral));
	this->base.vtable = &vtable;
	this->token = token;
	return (struct cst_cst *)this;
}

bool cst_isNumberLiteral (struct cst_cst *cst)
{
	return cst->vtable == &vtable;
}

int cst_getNumberLiteralValue (struct cst_cst *cst)
{
	return token_getNumberValue(((struct numberLiteral *)cst)->token);
}
