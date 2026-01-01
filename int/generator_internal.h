#ifndef GENERATOR_INTERNAL_H
#define GENERATOR_INTERNAL_H

#include "parser.h"

struct generator_generator {
	parser_Parser parser;
	FILE *stream;
};

#endif
