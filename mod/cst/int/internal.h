#ifndef CST_INTERNAL_H
#define CST_INTERNAL_H

#include "cst.h"

struct vtable {
	void (*destroy)(struct cst_cst *self);
	char *(*format)(struct cst_cst *self);
};

struct cst_cst {
	struct vtable *vtable;
};

#endif
