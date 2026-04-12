#include <stdlib.h>
#include <string.h>

#include "rpl/pass.h"

char *package;
char **namespaces;
int namespacec;

static Arena arena;

static struct l1_type *tfmType(struct ast_type *type);
static struct l1_stmt *tfmStmt(struct ast_statement *statement);

static char *tfmString(char *src)
{
	char *dest = arena_allocate(arena, strlen(src) + 1);
	return strcpy(dest, src);
}

static char **tfmStringArray(char **src, int count, int *out)
{
	int i;

	char **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = tfmString(src[i]);
	}

	return dest;
}

static struct l1_stmt *createStmt(enum l1_stmtType type)
{
	struct l1_stmt *s = arena_allocate(arena, sizeof(*s));
	s->type = type;
	return s;
}

static struct l1_decl *createDecl(enum l1_declType type)
{
	struct l1_decl *d = arena_allocate(arena, sizeof(*d));
	d->type = type;
	return d;
}

static struct l1_type *createType(enum l1_typeType type)
{
	struct l1_type *t = arena_allocate(arena, sizeof(*t));
	t->type = type;
	return t;
}

static struct l1_name *prependQualifier(char *identifier)
{
	struct l1_name *n = arena_allocate(arena, sizeof(*n));
	n->package = package;
	n->namespaces = namespaces;
	n->namespacec = namespacec;

	n->identifier = arena_allocate(arena, strlen(identifier) + 1);
	strcpy(n->identifier, identifier);

	return n;
}

static struct l1_name *tfmNameUnqual(struct ast_nameUnqual unqual)
{
	return prependQualifier(unqual.identifier);
}

static struct l1_name *tfmNameQual(struct ast_nameQual qual)
{
	struct l1_name *n = arena_allocate(arena, sizeof(*n));
	n->package = tfmString(qual.package);
	n->namespaces = tfmStringArray
		(qual.namespaces, qual.namespacec, &n->namespacec);
	n->identifier = tfmString(qual.identifier);
	return n;
}

static struct l1_name *tfmNameRel(struct ast_nameRel rel)
{
	struct l1_name *n = arena_allocate(arena, sizeof(*n));
	n->package = package;
	n->namespaces = tfmStringArray
		(rel.namespaces, rel.namespacec, &n->namespacec);
	n->identifier = tfmString(rel.identifier);
	return n;
}

static struct l1_name *tfmName(struct ast_name *name)
{
	switch (name->type) {
	case ast_nameUnqual: return tfmNameUnqual(name->as.unqual);
	case ast_nameQual: return tfmNameQual(name->as.qual);
	case ast_nameRel: return tfmNameRel(name->as.rel);
	}
	abort();
}

static struct l1_type **tfmTypeArray(struct ast_type **src, int count, int *out)
{
	int i;

	struct l1_type **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = tfmType(src[i]);
	}

	return dest;
}

static struct l1_type *tfmTypeStruct(struct ast_typeStruct struct_)
{
	struct l1_type *t = createType(l1_typeStruct);
	t->as.struct_.name = tfmName(struct_.name);
	t->as.struct_.gparams = tfmTypeArray
		(struct_.gparams, struct_.gparamc, &t->as.struct_.gparamc);
	return t;
}

static struct l1_type *tfmTypeRecord(struct ast_typeRecord record_)
{
	struct l1_type *t = createType(l1_typeRecord);
	t->as.record_.name = tfmName(record_.name);
	t->as.record_.gparams = tfmTypeArray
		(record_.gparams, record_.gparamc, &t->as.record_.gparamc);
	return t;
}

static struct l1_type *tfmTypeEnum(struct ast_typeEnum enum_)
{
	struct l1_type *t = createType(l1_typeEnum);
	t->as.enum_.name = tfmName(enum_.name);
	return t;
}

static struct l1_type *tfmTypePointer(struct ast_typePointer pointer)
{
	struct l1_type *t = createType(l1_typePointer);
	t->as.pointer.pointee = tfmType(pointer.pointee);
	return t;
}

static struct l1_type *tfmTypeParam(struct ast_typeParam param)
{
	struct l1_type *t = createType(l1_typeParam);
	t->as.param.identifier = tfmString(param.identifier);
	return t;
}

static struct l1_type *tfmType(struct ast_type *type)
{
	switch (type->type) {
	case ast_bool: return createType(l1_typeBool);
	case ast_ulong: return createType(l1_typeUlong);
	case ast_typeChar: return createType(l1_typeChar);
	case ast_typeUnit: return createType(l1_typeUnit);
	case ast_typeStruct: return tfmTypeStruct(type->as.struct_);
	case ast_typeRecord: return tfmTypeRecord(type->as.record);
	case ast_typeEnum: return tfmTypeEnum(type->as.enum_);
	case ast_typePointer: return tfmTypePointer(type->as.pointer);
	case ast_typeParam: return tfmTypeParam(type->as.param);
	}
	abort();
}

static struct l1_local *tfmLocal(struct ast_local *local)
{
	struct l1_local *dest = arena_allocate(arena, sizeof(*dest));
	dest->identifier = tfmString(local->identifier);
	dest->type = tfmType(local->type);
	return dest;
}

static struct l1_local **tfmLocalArray
(struct ast_local **locals, int localc, int *out)
{
	int i;

	struct l1_local **dest = arena_allocate(arena, localc * sizeof(*dest));
	*out = localc;

	for (i = 0; i < localc; i++) {
		dest[i] = tfmLocal(locals[i]);
	}

	return dest;
}

static struct l1_expr *tfmExpr(struct ast_expression *expr)
{
	return NULL;
}

static struct l1_stmt *tfmStmtBlock(struct ast_block block)
{
	int i;

	struct l1_stmt *s = createStmt(l1_stmtBlock);
	s->as.block.stmtc = block.stmtc;
	s->as.block.stmts = arena_allocate
		(arena, sizeof(*block.stmts) * block.stmtc);

	for (i = 0; i < block.stmtc; i++) {
		s->as.block.stmts[i] = tfmStmt(block.stmts[i]);
	}
	return s;
}

static struct l1_stmt *tfmStmtExpr(struct ast_expstm expstm)
{
	struct l1_stmt *s = createStmt(l1_stmtExpr);
	s->as.expstm.expr = tfmExpr(expstm.expression);
	return s;
}

static struct l1_stmt *tfmStmtReturn(struct ast_return return_)
{
	struct l1_stmt *s = createStmt(l1_stmtReturn);
	s->as.return_.expr = tfmExpr(return_.expression);
	return s;
}

static struct l1_stmt *tfmStmtWhile(struct ast_while while_)
{
	struct l1_stmt *s = createStmt(l1_stmtWhile);
	s->as.while_.condition = tfmExpr(while_.condition);
	s->as.while_.body = tfmStmt(while_.body);
	return s;
}

static struct l1_stmt *tfmStmtIf(struct ast_if if_)
{
	struct l1_stmt *s = createStmt(l1_stmtIf);
	s->as.if_.condition = tfmExpr(if_.condition);
	s->as.if_.thenbody = tfmStmt(if_.ifbody);
	s->as.if_.elsebody = if_.elsebody == NULL ?
		NULL : tfmStmt(if_.elsebody);
	return s;
}

static struct l1_stmt *tfmStmt(struct ast_statement *statement)
{
	switch (statement->type) {
	case ast_expstm: return tfmStmtExpr(statement->as.expstm);
	case ast_return: return tfmStmtReturn(statement->as.return_);
	case ast_block: return tfmStmtBlock(statement->as.block);
	case ast_while: return tfmStmtWhile(statement->as.while_);
	case ast_if: return tfmStmtIf(statement->as.if_);
	}
	abort();
}

static struct l1_decl *tfmDeclFn(struct ast_fn fn)
{
	struct l1_decl *d = createDecl(l1_declFn);
	d->as.fn.name = prependQualifier(fn.identifier);
	d->as.fn.params = tfmLocalArray(fn.params, fn.paramc, &d->as.fn.paramc);
	d->as.fn.gparams = tfmStringArray
		(fn.gparams, fn.gparamc, &d->as.fn.gparamc);
	d->as.fn.returnType = tfmType(fn.returnType);
	d->as.fn.locals = tfmLocalArray(fn.locals, fn.localc, &d->as.fn.localc);
	d->as.fn.body = tfmStmtBlock(fn.body)->as.block;
	return d;
}

static struct l1_decl *tfmDeclStruct(struct ast_declarationStruct s)
{
	struct l1_decl *d = createDecl(l1_declStruct);
	d->as.struct_.name = prependQualifier(s.identifier);
	d->as.struct_.gparams = tfmStringArray
		(s.gparams, s.gparamc, &d->as.struct_.gparamc);
	d->as.struct_.members = tfmLocalArray
		(s.members, s.memberc, &d->as.struct_.memberc);
	return d;
}

static struct l1_decl *tfmDeclRecord(struct ast_declarationRecord r)
{
	struct l1_decl *d = createDecl(l1_declRecord);
	d->as.record_.name = prependQualifier(r.identifier);
	d->as.record_.gparams =
		tfmStringArray(r.gparams, r.gparamc, &d->as.record_.gparamc);
	d->as.record_.members =
		tfmLocalArray(r.members, r.memberc, &d->as.record_.memberc);
	return d;
}

static struct l1_decl *tfmDeclEnum(struct ast_declarationEnum e)
{
	struct l1_decl *d = createDecl(l1_declEnum);
	d->as.enum_.name = prependQualifier(e.identifier);
	d->as.enum_.members =
		tfmStringArray(e.members, e.memberc, &d->as.enum_.memberc);
	return d;
}

static struct l1_decl *tfmDeclaration(struct ast_declaration *ast)
{
	switch (ast->type) {
	case ast_fn: return tfmDeclFn(ast->as.fn);
	case ast_declarationStruct: return tfmDeclStruct(ast->as.struct_);
	case ast_declarationRecord: return tfmDeclRecord(ast->as.record);
	case ast_declarationEnum: return tfmDeclEnum(ast->as.enum_);
	}
	abort();
}

static struct l1_root *tfmAst(struct ast_ast *ast)
{
	int i;

	struct l1_root *l1 = arena_allocate(arena, sizeof(*l1));

	package = arena_allocate(arena, strlen(ast->package) + 1);
	strcpy(package, ast->package);

	namespacec = ast->namespacec;
	namespaces = arena_allocate(arena, sizeof(*namespaces) * namespacec);
	for (i = 0; i < namespacec; i++) {
		namespaces[i] =
			arena_allocate(arena, strlen(ast->namespaces[i]) + 1);
		strcpy(namespaces[i], ast->namespaces[i]);
	}

	l1->declarationc = ast->declarationc;
	l1->declarations = arena_allocate
		(arena, sizeof(*l1->declarations) * l1->declarationc);

	for (i = 0; i < ast->declarationc; i++) {
		l1->declarations[i] =
			tfmDeclaration(ast->declarations[i]);
	}

	return l1;
}

struct l1_root *pass_resolveModules(struct ast_ast *ast, Arena l1Arena)
{
	arena = l1Arena;

	return tfmAst(ast);
}
