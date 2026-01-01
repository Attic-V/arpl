#ifndef IR_H
#define IR_H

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

#endif
