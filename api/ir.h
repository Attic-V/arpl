#ifndef IR_H
#define IR_H

typedef struct ir_instruction *ir_Instruction;

ir_Instruction ir_createImmediate (int id, int value);
ir_Instruction ir_createSum (int id, int left, int right);
ir_Instruction ir_createOutput (int id, int from);

void ir_destroyInstruction (ir_Instruction instruction);

void ir_setNext (ir_Instruction instruction, ir_Instruction next);
ir_Instruction ir_getNext (ir_Instruction instruction);

int ir_getId (ir_Instruction instruction);

bool ir_isImmediate (ir_Instruction instruction);
bool ir_isSum (ir_Instruction instruction);
bool ir_isOutput (ir_Instruction instruction);

int ir_getImmediateValue (ir_Instruction instruction);
int ir_getSumT1 (ir_Instruction instruction);
int ir_getSumT2 (ir_Instruction instruction);
int ir_getOutputT1 (ir_Instruction instruction);

#endif
