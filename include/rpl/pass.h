#ifndef PASS_H
#define PASS_H

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/intermediate/l1.h"

struct l1_root *pass_resolveModules
	(struct ast_ast *ast, Arena l1Arena, char *path);

#endif
