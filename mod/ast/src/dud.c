#include "internal.h"

#include <stdlib.h>
#include <string.h>

// Dud nodes are the AST equivalent of a CST error node. They exist because the
// AST is not suppost to contain error nodes and so it is the responsibility of
// the parser to emit error messages. If parsing is completed without any errors
// then the resulting AST should not contain any dud nodes.
struct dud {
	struct ast_ast base;
};

static struct ast_ast *copy (struct ast_ast *self)
{
	(void)self;
	return ast_createDud();
}

static void destroy (struct ast_ast *self)
{
	free(self);
}

static char *format (struct ast_ast *self)
{
	(void)self;
	return strdup("dud");
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

struct ast_ast *ast_createDud (void)
{
	struct dud *this = malloc(sizeof(struct dud));
	this->base.vtable = &vtable;
	return (struct ast_ast *)this;
}
