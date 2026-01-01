#ifndef EMITTER_INTERNAL_H
#define EMITTER_INTERNAL_H

#include "parser.h"

struct emitter_emitter {
	parser_Parser parser;
	FILE *stream;
	int nextTemp;
};

#endif
