#ifndef EMITTER_INTERNAL_H
#define EMITTER_INTERNAL_H

#include "emitter.h"

struct vtable {
	void (*destroy)(struct emitter_emitter *self);
	void (*emit)(struct emitter_emitter *self);
};

struct emitter_emitter {
	struct vtable *vtable;
	struct irgen_gen *gen;
	FILE *target;
};

#endif
