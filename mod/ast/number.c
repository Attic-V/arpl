#include "ast_internal.h"

#include <stdio.h>
#include <stdlib.h>

struct number {
	struct ast_ast base;
	int value;
};

static struct ast_ast *copy (struct ast_ast *self)
{
	struct number *this = (struct number *)self;
	return ast_createNumber(this->value);
}

static void destroy (struct ast_ast *self)
{
	free(self);
}

static char *format (struct ast_ast *self)
{
	struct number *this = (struct number *)self;

	char *format = "number (%d)";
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

struct ast_ast *ast_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct ast_ast *)this;
}

bool ast_isNumber (struct ast_ast *ast)
{
	return ast->vtable == &vtable;
}

int ast_getNumberValue (struct ast_ast *ast)
{
	return ((struct number *)ast)->value;
}
