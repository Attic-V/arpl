#include <stdio.h>

#include "rpl/intermediate/l1.h"

static void displayName(struct l1_name *n)
{
	int i;

	printf("%s:", n->package);

	for (i = 0; i < n->namespacec; i++) {
		printf("%s::", n->namespaces[i]);
	}

	printf("%s", n->identifier);
}

static void displayDeclFn(struct l1_declFn fn)
{
	displayName(fn.name);
	printf("\n");
}

static void displayDeclStruct(struct l1_declStruct struct_)
{
	displayName(struct_.name);
	printf("\n");
}

static void displayDeclRecord(struct l1_declRecord record_)
{
	displayName(record_.name);
	printf("\n");
}

static void displayDeclEnum(struct l1_declEnum enum_)
{
	displayName(enum_.name);
	printf("\n");
}

static void displayDecl(struct l1_decl *d)
{
	switch (d->type) {
	case l1_declFn: displayDeclFn(d->as.fn); break;
	case l1_declStruct: displayDeclStruct(d->as.struct_); break;
	case l1_declRecord: displayDeclRecord(d->as.record_); break;
	case l1_declEnum: displayDeclEnum(d->as.enum_); break;
	}
}

void l1_display(struct l1_root *l1)
{
	int i;

	for (i = 0; i < l1->declarationc; i++) {
		displayDecl(l1->declarations[i]);
	}
}
