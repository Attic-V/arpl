#ifndef AST_H
#define AST_H

#include "arena.h"
#include "token.h"

enum ast_type {
	ast_Dud,
	ast_Number,
	ast_Sum,
	ast_Difference,
	ast_Negation,
	ast_Product,
	ast_ExpressionStatement,
};

struct ast_ast {
	enum ast_type type;
	union {
		struct {
			enum token_type expected;
			enum token_type encountered;
		} dud;
		struct { int value; } number;
		struct { struct ast_ast *left; struct ast_ast *right; } sum;
		struct { struct ast_ast *left; struct ast_ast *right;
			} difference;
		struct { struct ast_ast *expression; } negation;
		struct { struct ast_ast *left; struct ast_ast *right; } product;
		struct { struct ast_ast *expression; } expressionStatement;
	} as;
};

struct ast_ast *ast_initDud (arena_Arena arena,
	enum token_type expected, enum token_type encountered);
struct ast_ast *ast_initNumber (arena_Arena arena, int value);
struct ast_ast *ast_initSum (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right);
struct ast_ast *ast_initDifference (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right);
struct ast_ast *ast_initNegation
	(arena_Arena arena, struct ast_ast *expression);
struct ast_ast *ast_initProduct
	(arena_Arena arena, struct ast_ast *left, struct ast_ast *right);
struct ast_ast *ast_initExpressionStatement
	(arena_Arena arena, struct ast_ast *expression);

char *ast_getTypeLabel (enum ast_type type);
void ast_display (struct ast_ast *ast);

#endif
