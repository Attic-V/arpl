#ifndef CST_INTERNAL_NUMBER_H
#define CST_INTERNAL_NUMBER_H

#include "internal.h"

struct number {
	struct cst_cst base;
	int value;
};

void numberDestroy (struct cst_cst *self);
void numberDisplay (struct cst_cst *self);

#endif
