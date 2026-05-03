#include <stdio.h>

#include "rpl/pass.h"

static Symboltable table;

static void visitDeclFunction(struct ast_fn function)
{
	if (symboltable_contains(table, function.identifier)) {
		fprintf(
			stderr, "redeclaration of function '%s'\n",
			function.identifier
		);
	} else {
		symboltable_add(table, function.identifier);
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

Symboltable pass_buildSymboltable(struct ast_ast *ast)
{
	table = symboltable_create();

	visitAst(ast);

	return table;
}
