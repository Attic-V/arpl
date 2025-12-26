#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct newline {
	struct cst_cst base;
};

static void destroy (struct cst_cst *self)
{
	free(self);
}

static void display (struct cst_cst *self)
{
	(void)self;
	printf("<newline>\n");
}

static struct vtable newlineVtable = {
	.destroy = destroy,
	.display = display,
};

struct cst_cst *cst_createNewline (void)
{
	struct newline *this = malloc(sizeof(struct newline));
	this->base.vtable = &newlineVtable;
	return (struct cst_cst *)this;
}
