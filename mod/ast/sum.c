#include "ast_internal.h"

#include <stdio.h>
#include <stdlib.h>

struct sum {
	struct ast_ast base;
	ast_Ast left;
	ast_Ast right;
};

static ast_Ast copy (ast_Ast self)
{
	struct sum *this = (struct sum *)self;
	return ast_createSum(ast_copy(this->left), ast_copy(this->right));
}

static void destroy (ast_Ast self)
{
	struct sum *this = (struct sum *)self;
	ast_destroy(this->left);
	ast_destroy(this->right);
	free(this);
}

static char *format (ast_Ast self)
{
	struct sum *this = (struct sum *)self;

	char *format = "sum (%s, %s)";
	char *formatA = ast_format(this->left);
	char *formatB = ast_format(this->right);

	int len = snprintf(NULL, 0, format, formatA, formatB);

	char *buf = malloc(len + 1);
	sprintf(buf, format, formatA, formatB);

	free(formatA);
	free(formatB);

	return buf;
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

ast_Ast ast_createSum (ast_Ast left, ast_Ast right)
{
	struct sum *this = malloc(sizeof(struct sum));
	this->base.vtable = &vtable;
	this->left = left;
	this->right = right;
	return (ast_Ast)this;
}

bool ast_isSum (ast_Ast ast)
{
	return ast->vtable == &vtable;
}

ast_Ast ast_getSumLeft (ast_Ast ast)
{
	return ((struct sum *)ast)->left;
}

ast_Ast ast_getSumRight (ast_Ast ast)
{
	return ((struct sum *)ast)->right;
}
