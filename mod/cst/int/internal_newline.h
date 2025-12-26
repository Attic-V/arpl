#ifndef CST_INTERNAL_NEWLINE_H
#define CST_INTERNAL_NEWLINE_H

#include "internal.h"

struct newline {
	struct cst_cst base;
};

void newlineDestroy (struct cst_cst *self);
void newlineDisplay (struct cst_cst *self);

#endif
