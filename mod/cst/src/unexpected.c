#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct unexpected {
	struct cst_cst base;
	char c;
};

static void unexpectedDestroy (struct cst_cst *self)
{
	free(self);
}

static void unexpectedDisplay (struct cst_cst *self)
{
	struct unexpected *this = (struct unexpected *)self;
	printf("<unexpected> %c\n", this->c);
}

static struct vtable unexpectedVtable = {
	.destroy = unexpectedDestroy,
	.display = unexpectedDisplay,
};

struct cst_cst *cst_createUnexpected (char c)
{
	struct unexpected *this = malloc(sizeof(struct unexpected));
	this->base.vtable = &unexpectedVtable;
	this->c = c;
	return (struct cst_cst *)this;
}
