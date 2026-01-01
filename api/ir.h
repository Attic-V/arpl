#ifndef IR_H
#define IR_H

#include "parser.h"

typedef struct ir_instruction *ir_Instruction;

ir_Instruction ir_createImmediate (int t0, int value);
ir_Instruction ir_createSum (int t0, int t1, int t2);
ir_Instruction ir_createOutput (int t0);

void ir_destroyInstruction (ir_Instruction instruction);

bool ir_isImmediate (ir_Instruction instruction);
bool ir_isSum (ir_Instruction instruction);
bool ir_isOutput (ir_Instruction instruction);

int ir_getImmediateT0 (ir_Instruction instruction);
int ir_getImmediateValue (ir_Instruction instruction);
int ir_getSumT0 (ir_Instruction instruction);
int ir_getSumT1 (ir_Instruction instruction);
int ir_getSumT2 (ir_Instruction instruction);
int ir_getOutputT0 (ir_Instruction instruction);

typedef struct ir_generator *ir_Generator;

ir_Generator ir_createGenerator (parser_Parser parser);
void ir_destroyGenerator (ir_Generator generator);

bool ir_hasInstruction (ir_Generator generator);
ir_Instruction ir_getInstruction (ir_Generator generator);

#endif
