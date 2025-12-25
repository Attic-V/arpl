#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

void cst_destroy (struct cst_cst *cst)
{
	cst->vtable->destroy(cst);
}

void cst_display (struct cst_cst *cst)
{
	cst->vtable->display(cst);
}
