#include "rpl/pass.h"

static SymbolTable table;

static void visitDeclFn(struct ast_fn fn)
{
	symbolTable_add(table, fn.identifier);
}

static void visitDeclStruct(struct ast_declarationStruct struct_)
{
	symbolTable_add(table, struct_.identifier);
}

static void visitDeclRecord(struct ast_declarationRecord record_)
{
	symbolTable_add(table, record_.identifier);
}

static void visitDeclEnum(struct ast_declarationEnum enum_)
{
	symbolTable_add(table, enum_.identifier);
}

static void visitDecl(struct ast_declaration *decl)
{
	switch (decl->type) {
	case ast_fn: visitDeclFn(decl->as.fn); break;
	case ast_declarationStruct: visitDeclStruct(decl->as.struct_); break;
	case ast_declarationRecord: visitDeclRecord(decl->as.record); break;
	case ast_declarationEnum: visitDeclEnum(decl->as.enum_); break;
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
