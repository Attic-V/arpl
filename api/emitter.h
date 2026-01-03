#ifndef EMITTER_H
#define EMITTER_H

#include <stdio.h>

#include "generator.h"

typedef struct emitter_emitter *emitter_Emitter;

emitter_Emitter emitter_create (generator_Generator generator);
void emitter_destroy (emitter_Emitter emitter);

void emitter_setTarget (emitter_Emitter emitter, FILE *stream);
void emitter_emit (emitter_Emitter emitter);

#endif
