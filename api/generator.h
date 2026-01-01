#ifndef GENERATOR_H
#define GENERATOR_H

#include "parser.h"

typedef struct generator_generator *generator_Generator;

generator_Generator generator_create (parser_Parser parser);
void generator_destroy (generator_Generator generator);

void generator_setTarget (generator_Generator generator, FILE *stream);
void generator_generate (generator_Generator generator);

#endif
