#ifndef CST_INTERNAL_UNEXPECTED_H
#define CST_INTERNAL_UNEXPECTED_H

#include "internal.h"

struct unexpected {
	struct cst_cst base;
	char c;
};

void unexpectedDestroy (struct cst_cst *self);
void unexpectedDisplay (struct cst_cst *self);

#endif
