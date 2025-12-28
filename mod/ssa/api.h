#ifndef SSA_API_H
#define SSA_API_H

struct ssa_ssa;

struct ssa_ssa *ssa_createNumber (int value);

struct ssa_ssa *ssa_copy (struct ssa_ssa *ssa);

void ssa_destroy (struct ssa_ssa *ssa);
void ssa_display (struct ssa_ssa *ssa);
char *ssa_format (struct ssa_ssa *ssa);

bool ssa_isNumber (struct ssa_ssa *ssa);

int ssa_getNumberValue (struct ssa_ssa *ssa);

#endif
