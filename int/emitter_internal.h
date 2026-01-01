#ifndef EMITTER_INTERNAL_H
#define EMITTER_INTERNAL_H

#include "parser.h"

struct emitter_emitter {
	ir_Generator generator;
	FILE *stream;
};

#endif
