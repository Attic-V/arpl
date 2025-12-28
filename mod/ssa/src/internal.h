#ifndef SSA_INTERNAL_H
#define SSA_INTERNAL_H

#include "ssa.h"

struct vtable {
	struct ssa_ssa *(*copy)(struct ssa_ssa *self);
	void (*destroy)(struct ssa_ssa *self);
	char *(*format)(struct ssa_ssa *self);
};

struct ssa_ssa {
	struct vtable *vtable;
};

#endif
