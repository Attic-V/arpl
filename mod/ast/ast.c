#include "ast.h"

static struct ast_ast *init (arena_Arena arena, enum ast_type type)
{
	struct ast_ast *ast = arena_alloc(arena, sizeof(*ast));
	ast->type = type;
	return ast;
}

struct ast_ast *ast_initDud (arena_Arena arena, enum ast_type expected)
{
	struct ast_ast *ast = init(arena, ast_Dud);
	ast->as.dud.expected = expected;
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
