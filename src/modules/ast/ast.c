#include "internal.h"

#include <stdio.h>

void ast_display (struct ast_ast ast)
{
	switch (ast.type) {
	case ast_type_empty:
		printf("empty\n");
		break;
	case ast_type_number:
		printf("number %d\n", ast.as.number.value);
		break;
	case ast_type_unexpected:
		printf("unexpected '%c'\n", ast.as.unexpected.c);
		break;
	}
}

