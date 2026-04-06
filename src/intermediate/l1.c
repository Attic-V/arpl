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

static void displayDecl(struct l1_declaration *d)
{
	displayName(d->name);
	printf("\n");
}

void l1_display(struct l1_root *l1)
{
	int i;

	for (i = 0; i < l1->declarationc; i++) {
		displayDecl(l1->declarations[i]);
	}
}
