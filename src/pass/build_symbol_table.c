#include <string.h>

#include "rpl/pass.h"

static Arena arena;
static SymbolTable table;

static char *ownString(char *string)
{
	return strcpy(arena_allocate(arena, strlen(string) + 1), string);
}

static struct symbol_symbol *createSymbol(enum symbol_type type)
{
	struct symbol_symbol *symbol = arena_allocate(arena, sizeof(*symbol));
	symbol->type = type;
	return symbol;
}

static void visitDeclFn(struct ast_fn fn)
{
	struct symbol_symbol *symbol = createSymbol(symbol_function);
	symbol->as.function.identifier = ownString(fn.identifier);
	symbolTable_add(table, fn.identifier, symbol);
}

static void visitDeclStruct(struct ast_declarationStruct struct_)
{
	struct symbol_symbol *symbol = createSymbol(symbol_struct);
	symbolTable_add(table, struct_.identifier, symbol);
}

static void visitDeclRecord(struct ast_declarationRecord record_)
{
	struct symbol_symbol *symbol = createSymbol(symbol_record);
	symbolTable_add(table, record_.identifier, symbol);
}

static void visitDeclEnum(struct ast_declarationEnum enum_)
{
	struct symbol_symbol *symbol = createSymbol(symbol_enum);
	symbolTable_add(table, enum_.identifier, symbol);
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

SymbolTable pass_buildSymbolTable(struct ast_ast *ast, Arena symbolArena)
{
	arena = symbolArena;
	table = symbolTable_create();

	visitAst(ast);

	return table;
}
