#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct number {
	struct cst_cst base;
	int value;
};

static void numberDestroy (struct cst_cst *self)
{
	free(self);
}

static void numberDisplay (struct cst_cst *self)
{
	struct number *this = (struct number *)self;
	printf("<number> %d\n", this->value);
}

static struct vtable numberVtable = {
	.destroy = numberDestroy,
	.display = numberDisplay,
};

struct cst_cst *cst_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &numberVtable;
	this->value = value;
	return (struct cst_cst *)this;
}
