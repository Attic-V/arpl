#ifndef AST_H
#define AST_H

#include "arena.h"

enum ast_type {
	ast_Dud,
	ast_Number,
	ast_Sum,
	ast_Difference,
	ast_Negation,
	ast_Product,
};

struct ast_ast {
	enum ast_type type;
	union {
		struct { enum ast_type expected; } dud;
		struct { int value; } number;
		struct { struct ast_ast *left; struct ast_ast *right; } sum;
		struct { struct ast_ast *left; struct ast_ast *right;
			} difference;
		struct { struct ast_ast *expression; } negation;
		struct { struct ast_ast *left; struct ast_ast *right; } product;
	} as;
};

struct ast_ast *ast_initDud (arena_Arena arena, enum ast_type expected);
struct ast_ast *ast_initNumber (arena_Arena arena, int value);
struct ast_ast *ast_initSum (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right);
struct ast_ast *ast_initDifference (arena_Arena arena,
	struct ast_ast *left, struct ast_ast *right);
struct ast_ast *ast_initNegation
	(arena_Arena arena, struct ast_ast *expression);
struct ast_ast *ast_initProduct
	(arena_Arena arena, struct ast_ast *left, struct ast_ast *right);

char *ast_getTypeLabel (enum ast_type type);
void ast_display (struct ast_ast *ast);

#endif
