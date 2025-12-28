#ifndef HIR_INTERNAL_H
#define HIR_INTERNAL_H

#include "hir.h"

struct vtable {
	struct hir_hir *(*copy)(struct hir_hir *self);
	void (*destroy)(struct hir_hir *self);
	char *(*format)(struct hir_hir *self);
};

struct hir_hir {
	struct vtable *vtable;
};

#endif
