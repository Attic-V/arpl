#include "emitter.h"
#include "emitter_internal.h"

#include <stdlib.h>

emitter_Emitter emitter_create (generator_Generator generator)
{
	emitter_Emitter emitter = malloc(sizeof(struct emitter_emitter));
	emitter->generator = generator;
	emitter->stream = NULL;
	return emitter;
}

void emitter_destroy (emitter_Emitter emitter)
{
	generator_destroy(emitter->generator);
	free(emitter);
}

void emitter_setTarget (emitter_Emitter emitter, FILE *stream)
{
	emitter->stream = stream;
}
