#ifndef GENERATOR_H
#define GENERATOR_H

#include "instruction.h"
#include "parser.h"

typedef struct generator_generator *generator_Generator;

generator_Generator generator_create (parser_Parser parser);
void generator_destroy (generator_Generator generator);

struct instruction_instruction generator_getInstruction
	(generator_Generator generator);

#endif
