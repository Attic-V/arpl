#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct newline {
	struct cst_cst base;
};

void newlineDestroy (struct cst_cst *self);
void newlineDisplay (struct cst_cst *self);

struct vtable newlineVtable = {
	.destroy = newlineDestroy,
	.display = newlineDisplay,
};

struct cst_cst *cst_createNewline (void)
{
	struct newline *this = malloc(sizeof(struct newline));
	this->base.vtable = &newlineVtable;
	return (struct cst_cst *)this;
}

void newlineDestroy (struct cst_cst *self)
{
	free(self);
}

void newlineDisplay (struct cst_cst *self)
{
	(void)self;
	printf("<newline>\n");
}
