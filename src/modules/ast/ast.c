#include "internal.h"

#include <stdio.h>

void ast_display (struct ast_ast ast)
{
	switch (ast.type) {
	case ast_type_expression:
		displayExpression(ast.as.expression);
		break;
	case ast_type_other:
		displayOther(ast.as.other);
		break;
	}
}

void displayExpression (struct ast_expression expression)
{
	switch (expression.type) {
	case ast_expressionType_number:
		printf("number %d\n", expression.as.number.value);
		break;
	}
}

void displayOther (struct ast_other other)
{
	switch (other.type) {
	case ast_otherType_empty:
		printf("empty\n");
		break;
	case ast_otherType_unexpected:
		printf("unexpected '%c'\n", other.as.unexpected.c);
		break;
	}
}

