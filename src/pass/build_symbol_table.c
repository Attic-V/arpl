#include <stdio.h>

#include "rpl/pass.h"

static SymbolTable table;

static void visitDeclFunction(struct ast_fn function)
{
	if (symbolTable_contains(table, function.identifier)) {
		fprintf(
			stderr, "redeclaration of function '%s'\n",
			function.identifier
		);
	} else {
		symbolTable_add(table, function.identifier);
	}
}

static void visitDecl(struct ast_declaration *decl)
{
	switch (decl->type) {
	case ast_fn: visitDeclFunction(decl->as.fn); break;
	case ast_declarationStruct: break;
	case ast_declarationRecord: break;
	case ast_declarationEnum: break;
	}
}

static void visitAst(struct ast_ast *ast)
{
	int i;

	for (i = 0; i < ast->declarationc; i++) {
		visitDecl(ast->declarations[i]);
	}
}

SymbolTable pass_buildSymbolTable(struct ast_ast *ast)
{
	table = symbolTable_create();

	visitAst(ast);

	return table;
}
