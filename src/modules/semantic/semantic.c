#include "internal.h"

#include <stdio.h>

void semantic_analyze (struct ast_ast ast)
{
	switch (ast.type) {
	case ast_type_expression:
		analyzeExpression(ast.as.expression);
		break;
	case ast_type_other:
		analyzeOther(ast.as.other);
		break;
	}
}

void analyzeExpression (struct ast_expression expression)
{
	switch (expression.type) {
	case ast_expressionType_number:
		break;
	}
}

void analyzeOther (struct ast_other other)
{
	switch (other.type) {
	case ast_otherType_empty:
		fprintf(stderr, "cannot have empty source\n");
		break;
	case ast_otherType_unexpected:
		fprintf(stderr,
			"unexpected character '%c'\n", other.as.unexpected.c);
		break;
	}
}

