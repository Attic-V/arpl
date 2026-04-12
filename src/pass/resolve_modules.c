#include <stdlib.h>
#include <string.h>

#include "rpl/pass.h"

char *package;
char **namespaces;
int namespacec;

static Arena arena;

static char *tfmString(char *src)
{
	char *dest = arena_allocate(arena, strlen(src) + 1);
	return strcpy(dest, src);
}

static char **copyStringArray(char **src, int count, int *out)
{
	int i;

	char **dest = arena_allocate(arena, sizeof(*dest) * count);
	*out = count;

	for (i = 0; i < count; i++) {
		dest[i] = arena_allocate(arena, strlen(src[i]) + 1);
		strcpy(dest[i], src[i]);
	}

	return dest;
}

static struct l1_decl *createDecl(enum l1_declType type)
{
	struct l1_decl *d = arena_allocate(arena, sizeof(*d));
	d->type = type;
	return d;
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

static struct l1_type *tfmType(struct ast_type *type)
{
	(void)type;
	return NULL;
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

static struct l1_decl *tfmDeclFn(struct ast_fn fn)
{
	struct l1_decl *d = createDecl(l1_declFn);
	d->as.fn.name = prependQualifier(fn.identifier);
	return d;
}

static struct l1_decl *tfmDeclStruct(struct ast_declarationStruct s)
{
	struct l1_decl *d = createDecl(l1_declStruct);
	d->as.struct_.name = prependQualifier(s.identifier);
	d->as.struct_.gparams = copyStringArray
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
		copyStringArray(r.gparams, r.gparamc, &d->as.record_.gparamc);
	d->as.record_.members =
		tfmLocalArray(r.members, r.memberc, &d->as.record_.memberc);
	return d;
}

static struct l1_decl *tfmDeclEnum(struct ast_declarationEnum e)
{
	struct l1_decl *d = createDecl(l1_declEnum);
	d->as.enum_.name = prependQualifier(e.identifier);
	d->as.enum_.members =
		copyStringArray(e.members, e.memberc, &d->as.enum_.memberc);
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
