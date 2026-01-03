#include "generator.h"
#include "generator_internal.h"

#include <stdlib.h>

void generator_destroy (generator_Generator generator)
{
	parser_destroy(generator->parser);
	free(generator->instructions);
	free(generator);
}

struct instruction_instruction generator_getInstruction
(generator_Generator generator)
{
	return generator->instructions[generator->current++];
}
