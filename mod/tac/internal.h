#ifndef TAC_INTERNAL_H
#define TAC_INTERNAL_H

#include "api.h"

struct vtable {
	struct tac_tac *(*copy)(struct tac_tac *self);
	void (*destroy)(struct tac_tac *self);
	char *(*format)(struct tac_tac *self);
};

struct tac_tac {
	struct vtable *vtable;
};

#endif
