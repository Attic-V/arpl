#ifndef arpl_x86_GEN_H
#define arpl_x86_GEN_H

#include "ir.h"

extern void (*CastTable[DataTypeType_Count][DataTypeType_Count])(DataType *from, DataType *to);

void gen_x86 (Ir *ir);

#endif
