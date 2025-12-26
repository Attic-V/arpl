#include "internal_number.h"

#include <stdio.h>
#include <stdlib.h>

void numberDestroy (struct cst_cst *self)
{
	free(self);
}

void numberDisplay (struct cst_cst *self)
{
	struct number *this = (struct number *)self;
	printf("<number> %d\n", this->value);
}

struct vtable numberVtable = {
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
