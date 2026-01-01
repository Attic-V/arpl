#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

struct output {
	struct ir_instruction base;
	int t1;
};

static void destroy (ir_Instruction self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

ir_Instruction ir_createOutput (int id, int t1)
{
	struct output *this = malloc(sizeof(*this));
	this->base.vtable = &vtable;
	this->base.id = id;
	this->t1 = t1;
	return (ir_Instruction)this;
}

int ir_getOutputT1 (ir_Instruction instruction)
{
	return ((struct output *)instruction)->t1;
}

bool ir_isOutput (ir_Instruction instruction)
{
	return instruction->vtable == &vtable;
}
