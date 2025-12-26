#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct cst_cst *cst_copy (struct cst_cst *cst)
{
	return cst->vtable->copy(cst);
}

void cst_destroy (struct cst_cst *cst)
{
	cst->vtable->destroy(cst);
}

void cst_display (struct cst_cst *cst)
{
	char *buf = cst_format(cst);
	puts(buf);
	free(buf);
}

char *cst_format (struct cst_cst *cst)
{
	return cst->vtable->format(cst);
}
