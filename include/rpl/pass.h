#ifndef rpl_PASS_H
#define rpl_PASS_H

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/symboltable.h"

void pass_verifyFileLocation(struct ast_ast *ast, char *path);
Symboltable pass_buildSymboltable(struct ast_ast *ast);

#endif
