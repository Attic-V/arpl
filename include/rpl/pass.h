#ifndef rpl_PASS_H
#define rpl_PASS_H

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/symbol_table.h"

void pass_verifyFileLocation(struct ast_ast *ast, char *path);
SymbolTable pass_buildSymbolTable(struct ast_ast *ast, Arena symbolArena);

#endif
