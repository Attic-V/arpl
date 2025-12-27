#ifndef AST_INTERNAL_H
#define AST_INTERNAL_H

#include "api.h"

struct vtable {
	struct ast_ast *(*copy)(struct ast_ast *self);
	void (*destroy)(struct ast_ast *self);
	char *(*format)(struct ast_ast *self);
};

struct ast_ast {
	struct vtable *vtable;
};

#endif
