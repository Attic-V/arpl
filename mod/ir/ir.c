#include "ir.h"
#include "ir_internal.h"

void ir_destroyInstruction (ir_Instruction instruction)
{
	instruction->vtable->destroy(instruction);
}

void ir_setNext (ir_Instruction instruction, ir_Instruction next)
{
	instruction->next = next;
}

ir_Instruction ir_getNext (ir_Instruction instruction)
{
	return instruction->next;
}

int ir_getId (ir_Instruction instruction)
{
	return instruction->id;
}
