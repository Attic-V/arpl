#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct empty {
	struct cst_cst base;
};

void emptyDestroy (struct cst_cst *self);
void emptyDisplay (struct cst_cst *self);

struct vtable emptyVtable = {
	.destroy = emptyDestroy,
	.display = emptyDisplay,
};

struct cst_cst *cst_createEmpty (void)
{
	struct empty *this = malloc(sizeof(struct empty));
	this->base.vtable = &emptyVtable;
	return (struct cst_cst *)this;
}

void emptyDestroy (struct cst_cst *self)
{
	free(self);
}

void emptyDisplay (struct cst_cst *self)
{
	(void)self;
	printf("<empty>\n");
}
