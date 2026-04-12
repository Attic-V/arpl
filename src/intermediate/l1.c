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

static void displayType(struct l1_type *type)
{
	printf("%%TYPE%%");
}

static void displayLocal(struct l1_local *local)
{
	printf("%s ", local->identifier);
	displayType(local->type);
}

static void displayDeclFn(struct l1_declFn fn)
{
	displayName(fn.name);
}

static void displayDeclStruct(struct l1_declStruct struct_)
{
	int i;

	printf("struct ");
	displayName(struct_.name);

	printf("<");
	for (i = 0; i < struct_.gparamc; i++) {
		printf("%s", struct_.gparams[i]);
		if (i < struct_.gparamc - 1) printf(", ");
	}
	printf("> {");
	for (i = 0; i < struct_.memberc; i++) {
		printf("\n\t");
		displayLocal(struct_.members[i]);
	}
	printf("\n}");
}

static void displayDeclRecord(struct l1_declRecord record_)
{
	int i;

	printf("record ");
	displayName(record_.name);

	printf("<");
	for (i = 0; i < record_.gparamc; i++) {
		printf("%s", record_.gparams[i]);
		if (i < record_.gparamc - 1) printf(", ");
	}
	printf(">");

	printf(" ");

	printf("{");
	for (i = 0; i < record_.memberc; i++) {
		printf("\n\t");
		displayLocal(record_.members[i]);
	}
	printf("\n}");
}

static void displayDeclEnum(struct l1_declEnum enum_)
{
	int i;

	printf("enum ");
	displayName(enum_.name);
	printf(" {\n");
	for (i = 0; i < enum_.memberc; i++) {
		printf("\t%s\n", enum_.members[i]);
	}
	printf("}");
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

		printf("\n");
		if (i < l1->declarationc - 1) printf("\n");
	}
}
