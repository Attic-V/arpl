#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

struct output {
	struct ir_instruction base;
	int t0;
};

static void destroy (ir_Instruction self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

ir_Instruction ir_createOutput (int t0)
{
	struct output *this = malloc(sizeof(*this));
	this->base.vtable = &vtable;
	this->t0 = t0;
	return (ir_Instruction)this;
}

int ir_getOutputT0 (ir_Instruction instruction)
{
	return ((struct output *)instruction)->t0;
}

bool ir_isOutput (ir_Instruction instruction)
{
	return instruction->vtable == &vtable;
}
