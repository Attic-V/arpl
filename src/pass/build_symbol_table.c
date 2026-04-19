#include <stdlib.h>
#include <string.h>

#include "rpl/pass.h"

static struct symbol_type *tfmType(struct ast_type *type);

static Arena arena;
static SymbolTable table;

static char *ownString(char *string)
{
	return strcpy(arena_allocate(arena, strlen(string) + 1), string);
}

static char **ownString_array(char **src, int count, int *out)
{
	int i;

	char **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = ownString(src[i]);
	}

	return dest;
}

static struct symbol_name *createName(enum symbol_nameType type)
{
	struct symbol_name *name = arena_allocate(arena, sizeof(*name));
	name->type = type;
	return name;
}

static struct symbol_type *createType(enum symbol_typeType type)
{
	struct symbol_type *t = arena_allocate(arena, sizeof(*t));
	t->type = type;
	return t;
}

static struct symbol_namespace *tfmNamespace(struct ast_namespace *namespace)
{
	struct symbol_namespace *s = arena_allocate(arena, sizeof(*s));
	s->segmentv = ownString_array(
		namespace->segmentv, namespace->segmentc,
		&s->segmentc
	);
	return s;
}

static struct symbol_name *tfmNameUnqual(struct ast_nameUnqual unqual)
{
	struct symbol_name *name = createName(symbol_nameUnqual);
	name->as.unqual.identifier = ownString(unqual.identifier);
	return name;
}

static struct symbol_name *tfmNameQual(struct ast_nameQual qual)
{
	struct symbol_name *name = createName(symbol_nameQual);
	name->as.qual.namespace = tfmNamespace(qual.namespace);
	name->as.qual.identifier = ownString(qual.identifier);
	return name;
}

static struct symbol_name *tfmName(struct ast_name *name)
{
	switch (name->type) {
	case ast_nameUnqual: return tfmNameUnqual(name->as.unqual);
	case ast_nameQual: return tfmNameQual(name->as.qual);
	}
	abort();
}

static struct symbol_type **tfmType_array(
	struct ast_type **typev, int typec,
	int *out
)
{
	int i;

	struct symbol_type **t = arena_allocate(arena, sizeof(*t) * typec);
	*out = typec;

	for (i = 0; i < typec; i++) {
		t[i] = tfmType(typev[i]);
	}

	return t;
}

static struct symbol_type *tfmTypeStruct(struct ast_typeStruct struct_)
{
	struct symbol_type *type = createType(symbol_typeStruct);
	type->as.struct_.name = tfmName(struct_.name);
	type->as.struct_.gparamv = tfmType_array(
		struct_.gparams, struct_.gparamc,
		&type->as.struct_.gparamc
	);
	return type;
}

static struct symbol_type *tfmTypeRecord(struct ast_typeRecord record_)
{
	struct symbol_type *type = createType(symbol_typeRecord);
	type->as.record_.name = tfmName(record_.name);
	type->as.record_.gparamv = tfmType_array(
		record_.gparams, record_.gparamc,
		&type->as.record_.gparamc
	);
	return type;
}

static struct symbol_type *tfmTypePointer(struct ast_typePointer pointer)
{
	struct symbol_type *type = createType(symbol_typePointer);
	type->as.pointer.pointee = tfmType(pointer.pointee);
	return type;
}

static struct symbol_type *tfmTypeParam(struct ast_typeParam param)
{
	struct symbol_type *type = createType(symbol_typeParam);
	type->as.param.identifier = ownString(param.identifier);
	return type;
}

static struct symbol_type *tfmTypeEnum(struct ast_typeEnum enum_)
{
	struct symbol_type *type = createType(symbol_typeEnum);
	type->as.enum_.name = tfmName(enum_.name);
	return type;
}

static struct symbol_type *tfmType(struct ast_type *type)
{
	switch (type->type) {
	case ast_bool: return createType(symbol_typeBool);
	case ast_ulong: return createType(symbol_typeUlong);
	case ast_typeStruct: return tfmTypeStruct(type->as.struct_);
	case ast_typeRecord: return tfmTypeRecord(type->as.record);
	case ast_typePointer: return tfmTypePointer(type->as.pointer);
	case ast_typeParam: return tfmTypeParam(type->as.param);
	case ast_typeChar: return createType(symbol_typeChar);
	case ast_typeEnum: return tfmTypeEnum(type->as.enum_);
	case ast_typeUnit: return createType(symbol_typeUnit);
	}
	abort();
}

static struct symbol_symbol *createSymbol(enum symbol_symbolType type)
{
	struct symbol_symbol *symbol = arena_allocate(arena, sizeof(*symbol));
	symbol->type = type;
	return symbol;
}

static struct symbol_local *tfmLocal(struct ast_local *local)
{
	struct symbol_local *l = arena_allocate(arena, sizeof(*l));
	l->identifier = ownString(local->identifier);
	l->type = tfmType(local->type);
	return l;
}

static struct symbol_local **tfmLocal_array(
	struct ast_local **src,
	int count,
	int *out
)
{
	int i;

	struct symbol_local **dst = arena_allocate(arena, sizeof(*dst) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dst[i] = tfmLocal(src[i]);
	}

	return dst;
}

static void visitDeclFn(struct ast_fn fn)
{
	struct symbol_symbol *symbol = createSymbol(symbol_function);

	symbol->as.function.identifier = ownString(fn.identifier);
	symbol->as.function.paramv = tfmLocal_array(
		fn.params, fn.paramc,
		&symbol->as.function.paramc
	);
	symbol->as.function.gparamv = ownString_array(
		fn.gparams, fn.gparamc,
		&symbol->as.function.gparamc
	);
	symbol->as.function.returnType = tfmType(fn.returnType);
	symbol->as.function.localv = tfmLocal_array(
		fn.locals, fn.localc,
		&symbol->as.function.localc
	);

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
