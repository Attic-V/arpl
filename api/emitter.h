#ifndef EMITTER_H
#define EMITTER_H

#include <stdio.h>

#include "parser.h"

typedef struct emitter_emitter *emitter_Emitter;

emitter_Emitter emitter_create (parser_Parser parser);
void emitter_destroy (emitter_Emitter emitter);

void emitter_setTarget (emitter_Emitter emitter, FILE *stream);
void emitter_emit (emitter_Emitter emitter);

#endif
