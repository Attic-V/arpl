#ifndef MIR_API_H
#define MIR_API_H

struct mir_mir;

struct mir_mir *mir_createNumber (int value);

struct mir_mir *mir_copy (struct mir_mir *mir);

void mir_destroy (struct mir_mir *mir);
void mir_display (struct mir_mir *mir);
char *mir_format (struct mir_mir *mir);

bool mir_isNumber (struct mir_mir *mir);

int mir_getNumberValue (struct mir_mir *mir);

#endif
