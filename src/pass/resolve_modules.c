#include <stdlib.h>
#include <string.h>

#include "rpl/pass.h"

char *package;
char **namespaces;
int namespacec;

static Arena arena;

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
	return d;
}

static struct l1_decl *tfmDeclRecord(struct ast_declarationRecord r)
{
	struct l1_decl *d = createDecl(l1_declRecord);
	d->as.record_.name = prependQualifier(r.identifier);
	d->as.record_.gparams =
		copyStringArray(r.gparams, r.gparamc, &d->as.record_.gparamc);
	return d;
}

static struct l1_decl *tfmDeclEnum(struct ast_declarationEnum e)
{
	int i;
	int count;

	struct l1_decl *d = createDecl(l1_declEnum);
	d->as.enum_.name = prependQualifier(e.identifier);

	d->as.enum_.memberc = count = e.memberc;
	d->as.enum_.members = arena_allocate(arena, count * sizeof(*e.members));

	for (i = 0; i < count; i++) {
		d->as.enum_.members[i] =
			arena_allocate(arena, 1 + strlen(e.members[i]));
		strcpy(d->as.enum_.members[i], e.members[i]);
	}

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
