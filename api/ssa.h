#ifndef SSA_API_H
#define SSA_API_H

/**
 * \defgroup ssa_api SSA Api
 * \brief Static Single Assignment
 *
 * This API is currently highly subject to change and as a result is not
 * documented.
 */

typedef struct ssa_ssa *ssa_Ssa;

ssa_Ssa ssa_createNumber (int value);

ssa_Ssa ssa_copy (ssa_Ssa ssa);

void ssa_destroy (ssa_Ssa ssa);

void ssa_display (ssa_Ssa ssa);

char *ssa_format (ssa_Ssa ssa);

bool ssa_isNumber (ssa_Ssa ssa);

int ssa_getNumberValue (ssa_Ssa ssa);

#endif
