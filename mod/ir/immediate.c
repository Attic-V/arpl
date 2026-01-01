#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

struct immediate {
	struct ir_instruction base;
	int value;
};

static void destroy (ir_Instruction self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

ir_Instruction ir_createImmediate (int id, int value)
{
	struct immediate *this = malloc(sizeof(struct immediate));
	this->base.vtable = &vtable;
	this->base.id = id;
	this->value = value;
	return (ir_Instruction)this;
}

int ir_getImmediateValue (ir_Instruction instruction)
{
	return ((struct immediate *)instruction)->value;
}

bool ir_isImmediate (ir_Instruction instruction)
{
	return instruction->vtable == &vtable;
}
