#ifndef IRGEN_H
#define IRGEN_H

#include "ir.h"
#include "parser.h"

typedef struct irgen_generator *irgen_Generator;

irgen_Generator irgen_createGenerator (parser_Parser parser);
void irgen_destroyGenerator (irgen_Generator generator);

bool irgen_hasInstruction (irgen_Generator generator);
ir_Instruction irgen_getInstruction (irgen_Generator generator);

#endif
