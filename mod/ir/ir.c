#include "ir.h"
#include "ir_internal.h"

void ir_destroyInstruction (ir_Instruction instruction)
{
	instruction->vtable->destroy(instruction);
}
