#include "ast.h"

#include <stdio.h>
#include <stdlib.h>

static struct ast_ast *init (arena_Arena arena, enum ast_type type)
{
	struct ast_ast *ast = arena_alloc(arena, sizeof(*ast));
	ast->type = type;
	return ast;
}

struct ast_ast *ast_initDud
(arena_Arena arena, enum token_type expected, enum token_type encountered)
{
	struct ast_ast *ast = init(arena, ast_Dud);
	ast->as.dud.expected = expected;
	ast->as.dud.encountered = encountered;
	return ast;
}

struct ast_ast *ast_initNumber (arena_Arena arena, int value)
{
	struct ast_ast *ast = init(arena, ast_Number);
	ast->as.number.value = value;
	return ast;
}

struct ast_ast *ast_initSum (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right
)
{
	struct ast_ast *ast = init(arena, ast_Sum);
	ast->as.sum.left = left;
	ast->as.sum.right = right;
	return ast;
}

struct ast_ast *ast_initDifference (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right)
{
	struct ast_ast *ast = init(arena, ast_Difference);
	ast->as.difference.left = left;
	ast->as.difference.right = right;
	return ast;
}

struct ast_ast *ast_initNegation (arena_Arena arena, struct ast_ast *expression)
{
	struct ast_ast *ast = init(arena, ast_Negation);
	ast->as.negation.expression = expression;
	return ast;
}

struct ast_ast *ast_initProduct
(arena_Arena arena, struct ast_ast *left, struct ast_ast *right)
{
	struct ast_ast *ast = init(arena, ast_Product);
	ast->as.product.left = left;
	ast->as.product.right = right;
	return ast;
}

struct ast_ast *ast_initExpressionStatement
(arena_Arena arena, struct ast_ast *expression)
{
	struct ast_ast *ast = init(arena, ast_ExpressionStatement);
	ast->as.expressionStatement.expression = expression;
	return ast;
}

char *ast_getTypeLabel (enum ast_type type)
{
	switch (type) {
	case ast_Dud: return "Dud";
	case ast_Number: return "Number";
	case ast_Sum: return "Sum";
	case ast_Difference: return "Difference";
	case ast_Negation: return "Negation";
	case ast_Product: return "Product";
	case ast_ExpressionStatement: return "ExpressionStatement";
	}

	abort();
}

static void display (struct ast_ast *ast, int depth)
{
	printf("%*s%s", depth, "", ast_getTypeLabel(ast->type));

	switch (ast->type) {
	case ast_Dud:
		printf(" (%s %s)",
			token_getTypeLabel(ast->as.dud.expected),
			token_getTypeLabel(ast->as.dud.encountered)
		);
		break;
	case ast_Number:
		printf(" (%d)", ast->as.number.value);
		break;
	case ast_Sum: break;
	case ast_Difference: break;
	case ast_Negation: break;
	case ast_Product: break;
	case ast_ExpressionStatement: break;
	}
	puts("");

	switch (ast->type) {
	case ast_Dud: break;
	case ast_Number: break;
	case ast_Sum:
		display(ast->as.sum.left, depth + 1);
		display(ast->as.sum.right, depth + 1);
		break;
	case ast_Difference:
		display(ast->as.difference.left, depth + 1);
		display(ast->as.difference.right, depth + 1);
		break;
	case ast_Negation:
		display(ast->as.negation.expression, depth + 1);
		break;
	case ast_Product:
		display(ast->as.product.left, depth + 1);
		display(ast->as.product.right, depth + 1);
		break;
	case ast_ExpressionStatement:
		display(ast->as.expressionStatement.expression, depth + 1);
		break;
	}
}

void ast_display (struct ast_ast *ast)
{
	display(ast, 0);
}
