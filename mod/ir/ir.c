#include "ir.h"
#include "ir_internal.h"

void ir_destroyInstruction (ir_Instruction instruction)
{
	instruction->vtable->destroy(instruction);
}

int ir_getId (ir_Instruction instruction)
{
	return instruction->id;
}
