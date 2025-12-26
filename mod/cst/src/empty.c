#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct empty {
	struct cst_cst base;
};

static void destroy (struct cst_cst *self)
{
	free(self);
}

static void display (struct cst_cst *self)
{
	(void)self;
	printf("<empty>\n");
}

static struct vtable vtable = {
	.destroy = destroy,
	.display = display,
};

struct cst_cst *cst_createEmpty (void)
{
	struct empty *this = malloc(sizeof(struct empty));
	this->base.vtable = &vtable;
	return (struct cst_cst *)this;
}
