#include "ast_internal.h"

#include <stdio.h>
#include <stdlib.h>

struct ast_ast *ast_copy (struct ast_ast *ast)
{
	if (!ast) return NULL;

	return ast->vtable->copy(ast);
}

void ast_destroy (struct ast_ast *ast)
{
	if (!ast) return;

	ast->vtable->destroy(ast);
}

void ast_display (struct ast_ast *ast)
{
	char *format = ast_format(ast);
	puts(format);
	free(format);
}

char *ast_format (struct ast_ast *ast)
{
	return ast->vtable->format(ast);
}
