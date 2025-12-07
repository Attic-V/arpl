#include "internal.h"

#include <stdio.h>

void semantic_analyze (struct ast_ast ast)
{
	switch (ast.type) {
	case ast_type_empty:
		fprintf(stderr, "cannot have empty source\n");
		break;
	case ast_type_number:
		break;
	}
}

