#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <limits.h>
#include <unistd.h>

#include "rpl/pass.h"
#include "rpl/posix_compat.h"

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static char *package;
static char **namespaces;
static int namespacec;

static char *sourcePath;

static Arena arena;

static struct l1_type *tfmType(struct ast_type *type);
static struct l1_expr *tfmExpr(struct ast_expression *expr);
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

static struct l1_expr *createExpr(enum l1_exprType type)
{
	struct l1_expr *e = arena_allocate(arena, sizeof(*e));
	e->type = type;
	return e;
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

static struct l1_expr **tfmExpr_array
(struct ast_expression **src, int count, int *out)
{
	int i;

	struct l1_expr **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = tfmExpr(src[i]);
	}

	return dest;
}

static struct l1_expr *tfmExprNumber(struct ast_number number)
{
	struct l1_expr *e = createExpr(l1_exprNumber);
	e->as.number.value = number.value;
	return e;
}

static struct l1_expr *tfmExprBoolean(struct ast_boolean boolean)
{
	struct l1_expr *e = createExpr(l1_exprBoolean);
	e->as.boolean.value = boolean.value;
	return e;
}

static struct l1_expr *tfmExprVar(struct ast_var var)
{
	struct l1_expr *e = createExpr(l1_exprVar);
	e->as.var.identifier = tfmString(var.identifier);
	return e;
}

static struct l1_expr *tfmExprGroup(struct ast_group group)
{
	struct l1_expr *e = createExpr(l1_exprGroup);
	e->as.group.expr = tfmExpr(group.expression);
	return e;
}

static struct l1_expr *tfmExprCall(struct ast_call call)
{
	struct l1_expr *e = createExpr(l1_exprCall);
	e->as.call.callee = tfmExpr(call.callee);
	e->as.call.args = tfmExpr_array(call.args, call.argc, &e->as.call.argc);
	e->as.call.gparams = tfmTypeArray
		(call.gparams, call.gparamc, &e->as.call.gparamc);
	return e;
}

static struct l1_expr *tfmExprNot(struct ast_not not)
{
	struct l1_expr *e = createExpr(l1_exprNot);
	e->as.not.expr = tfmExpr(not.expression);
	return e;
}

static struct l1_expr *tfmExprNegate(struct ast_negate negate)
{
	struct l1_expr *e = createExpr(l1_exprNegate);
	e->as.negate.expr = tfmExpr(negate.expression);
	return e;
}

static struct l1_expr *tfmExprProduct(struct ast_product product)
{
	struct l1_expr *e = createExpr(l1_exprProduct);
	e->as.product.left = tfmExpr(product.left);
	e->as.product.right = tfmExpr(product.right);
	return e;
}

static struct l1_expr *tfmExprSum(struct ast_sum sum)
{
	struct l1_expr *e = createExpr(l1_exprSum);
	e->as.sum.left = tfmExpr(sum.left);
	e->as.sum.right = tfmExpr(sum.right);
	return e;
}

static struct l1_expr *tfmExprDiff(struct ast_diff diff)
{
	struct l1_expr *e = createExpr(l1_exprDiff);
	e->as.diff.left = tfmExpr(diff.left);
	e->as.diff.right = tfmExpr(diff.right);
	return e;
}

static struct l1_expr *tfmExprLess(struct ast_less less)
{
	struct l1_expr *e = createExpr(l1_exprLess);
	e->as.less.left = tfmExpr(less.left);
	e->as.less.right = tfmExpr(less.right);
	return e;
}

static struct l1_expr *tfmExprEqual(struct ast_equal equal)
{
	struct l1_expr *e = createExpr(l1_exprEqual);
	e->as.equal.left = tfmExpr(equal.left);
	e->as.equal.right = tfmExpr(equal.right);
	return e;
}

static struct l1_expr *tfmExprAnd(struct ast_and and)
{
	struct l1_expr *e = createExpr(l1_exprAnd);
	e->as.and.left = tfmExpr(and.left);
	e->as.and.right = tfmExpr(and.right);
	return e;
}

static struct l1_expr *tfmExprOr(struct ast_or or)
{
	struct l1_expr *e = createExpr(l1_exprOr);
	e->as.or.left = tfmExpr(or.left);
	e->as.or.right = tfmExpr(or.right);
	return e;
}

static struct l1_expr *tfmExprAssign(struct ast_assign assign)
{
	struct l1_expr *e = createExpr(l1_exprAssign);
	e->as.assign.left = tfmExpr(assign.left);
	e->as.assign.right = tfmExpr(assign.right);
	return e;
}

static struct l1_expr *tfmExprAccess(struct ast_access access)
{
	struct l1_expr *e = createExpr(l1_exprAccess);
	e->as.access.expr = tfmExpr(access.expression);
	e->as.access.member = tfmString(access.member);
	return e;
}

static struct l1_expr *tfmExprRef(struct ast_ref ref)
{
	struct l1_expr *e = createExpr(l1_exprRef);
	e->as.ref.expr = tfmExpr(ref.expression);
	return e;
}

static struct l1_expr *tfmExprDeref(struct ast_deref deref)
{
	struct l1_expr *e = createExpr(l1_exprDeref);
	e->as.deref.expr = tfmExpr(deref.expression);
	return e;
}

static struct l1_expr *tfmExprIndex(struct ast_index index)
{
	struct l1_expr *e = createExpr(l1_exprIndex);
	e->as.index.left = tfmExpr(index.left);
	e->as.index.right = tfmExpr(index.right);
	return e;
}

static struct l1_expr *tfmExprChar(struct ast_character character)
{
	struct l1_expr *e = createExpr(l1_exprChar);
	e->as.char_.value = character.value;
	return e;
}

static struct l1_expr *tfmExprArray(struct ast_array array)
{
	struct l1_expr *e = createExpr(l1_exprArray);
	e->as.array.elementType = tfmType(array.elementType);
	e->as.array.elements = tfmExpr_array
		(array.elements, array.elementc, &e->as.array.elementc);
	return e;
}

static struct l1_expr *tfmExprString(struct ast_string string)
{
	struct l1_expr *e = createExpr(l1_exprString);
	e->as.string.value = tfmString(string.value);
	return e;
}

static struct l1_expr *tfmExprEnum(struct ast_enumerable enum_)
{
	struct l1_expr *e = createExpr(l1_exprEnum);
	e->as.enum_.name = tfmName(enum_.enum_);
	e->as.enum_.member = tfmString(enum_.member);
	return e;
}

static struct l1_expr *tfmExpr(struct ast_expression *expr)
{
	switch (expr->type) {
	case ast_number: return tfmExprNumber(expr->as.number);
	case ast_boolean: return tfmExprBoolean(expr->as.boolean);
	case ast_var: return tfmExprVar(expr->as.var);
	case ast_group: return tfmExprGroup(expr->as.group);
	case ast_call: return tfmExprCall(expr->as.call);
	case ast_not: return tfmExprNot(expr->as.not);
	case ast_negate: return tfmExprNegate(expr->as.negate);
	case ast_product: return tfmExprProduct(expr->as.product);
	case ast_sum: return tfmExprSum(expr->as.sum);
	case ast_diff: return tfmExprDiff(expr->as.diff);
	case ast_less: return tfmExprLess(expr->as.less);
	case ast_equal: return tfmExprEqual(expr->as.equal);
	case ast_and: return tfmExprAnd(expr->as.and);
	case ast_or: return tfmExprOr(expr->as.or);
	case ast_assign: return tfmExprAssign(expr->as.assign);
	case ast_access: return tfmExprAccess(expr->as.access);
	case ast_ref: return tfmExprRef(expr->as.ref);
	case ast_deref: return tfmExprDeref(expr->as.deref);
	case ast_index: return tfmExprIndex(expr->as.index);
	case ast_character: return tfmExprChar(expr->as.character);
	case ast_array: return tfmExprArray(expr->as.array);
	case ast_string: return tfmExprString(expr->as.string);
	case ast_enumerable: return tfmExprEnum(expr->as.enumerable);
	case ast_unit: return createExpr(l1_exprUnit);
	}
	abort();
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

static struct l1_decl **tfmDecl_array
(struct ast_declaration **src, int count, int *out)
{
	int i;

	struct l1_decl **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = tfmDeclaration(src[i]);
	}

	return dest;
}

static char *getParent(void)
{
	int i;

	char *buf = strcpy(malloc(strlen(package) + 1), package);

	for (i = 0; i < namespacec; i++) {
		size_t req = strlen(buf) + 1 + strlen(namespaces[i]) + 1;
		buf = realloc(buf, req);

		strcat(buf, "/");
		strcat(buf, namespaces[i]);
	}

	return buf;
}

static char *canonicalDir(char *path)
{
	char *tmp = malloc(strlen(path) + 1);
	char *resolved = malloc(PATH_MAX);

	strcpy(tmp, path);
	realpath(dirname(tmp), resolved);

	free(tmp);
	return resolved;
}

static bool parentMatches(char *full, char *parent)
{
	char *f = full + strlen(full) - 1;
	char *p = parent + strlen(parent) - 1;

	for (;;) {
		char *f_start, *p_start;

		char *f_end = f;
		char *p_end = p;

		while (f >= full && *f != '/') f--;
		f_start = f + 1;

		while (p >= parent && *p != '/') p--;
		p_start = p + 1;

		if ((p_end - p_start) != (f_end - f_start)) return false;
		if (strncmp(f_start, p_start, f_end - f_start + 1)) {
			return false;
		}
		if (p < parent) return true;

		f--;
		p--;

		if (f < full) return false;
	}
}

static void verifyPath(void)
{
	char *parentPath = getParent();
	char *canonDir = canonicalDir(sourcePath);

	if (!parentMatches(canonDir, parentPath)) {
		fprintf(stderr,
			"file path does not match expacted parent '%s'\n",
			parentPath
		);
	}

	free(parentPath);
	free(canonDir);
}

static struct l1_root *tfmAst(struct ast_ast *ast)
{
	struct l1_root *l1 = arena_allocate(arena, sizeof(*l1));

	package = tfmString(ast->package);
	namespaces =
		tfmStringArray(ast->namespaces, ast->namespacec, &namespacec);

	l1->declarations = tfmDecl_array
		(ast->declarations, ast->declarationc, &l1->declarationc);

	verifyPath();

	return l1;
}

struct l1_root *pass_resolveModules
(struct ast_ast *ast, Arena l1Arena, char *path)
{
	arena = l1Arena;
	sourcePath = path;

	return tfmAst(ast);
}
