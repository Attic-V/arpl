#ifndef MIR_INTERNAL_H
#define MIR_INTERNAL_H

#include "mir.h"

struct vtable {
	struct mir_mir *(*copy)(struct mir_mir *self);
	void (*destroy)(struct mir_mir *self);
	char *(*format)(struct mir_mir *self);
};

struct mir_mir {
	struct vtable *vtable;
};

#endif
