#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

struct immediate {
	struct ir_instruction base;
	int t0;
	int value;
};

static void destroy (ir_Instruction self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

ir_Instruction ir_createImmediate (int t0, int value)
{
	struct immediate *this = malloc(sizeof(struct immediate));
	this->base.vtable = &vtable;
	this->t0 = t0;
	this->value = value;
	return (ir_Instruction)this;
}

int ir_getImmediateT0 (ir_Instruction instruction)
{
	return ((struct immediate *)instruction)->t0;
}

int ir_getImmediateValue (ir_Instruction instruction)
{
	return ((struct immediate *)instruction)->value;
}

bool ir_isImmediate (ir_Instruction instruction)
{
	return instruction->vtable == &vtable;
}
