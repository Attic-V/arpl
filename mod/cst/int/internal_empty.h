#ifndef CST_INTERNAL_EMPTY_H
#define CST_INTERNAL_EMPTY_H

#include "internal.h"

struct empty {
	struct cst_cst base;
};

void emptyDestroy (struct cst_cst *self);
void emptyDisplay (struct cst_cst *self);

#endif
