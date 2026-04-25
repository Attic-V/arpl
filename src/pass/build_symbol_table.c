#include "rpl/pass.h"

SymbolTable pass_buildSymbolTable(struct ast_ast *ast)
{
	return symbolTable_create();
}
