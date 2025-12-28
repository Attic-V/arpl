#ifndef EMITTER_API_H
#define EMITTER_API_H

#include <stdio.h>

#include "irgen.h"

struct emitter_emitter;

struct emitter_emitter *emitter_createCEmitter(void);

void emitter_destroy (struct emitter_emitter *emitter);
void emitter_attach (struct emitter_emitter *emitter, struct irgen_gen *gen);
void emitter_detach (struct emitter_emitter *emitter);
void emitter_target (struct emitter_emitter *emitter, FILE *stream);
void emitter_emit (struct emitter_emitter *emitter);

#endif
