#ifndef EMITTER_INTERNAL_H
#define EMITTER_INTERNAL_H

#include "generator.h"

struct emitter_emitter {
	generator_Generator generator;
	FILE *stream;
};

#endif
