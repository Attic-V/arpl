#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

struct sum {
	struct ir_instruction base;
	int t0, t1, t2;
};

static void destroy (ir_Instruction self)
{
	free(self);
}

static struct vtable vtable = {
	.destroy = destroy,
};

ir_Instruction ir_createSum (int t0, int t1, int t2)
{
	struct sum *this = malloc(sizeof(*this));
	this->base.vtable = &vtable;
	this->t0 = t0;
	this->t1 = t1;
	this->t2 = t2;
	return (ir_Instruction)this;
}

int ir_getSumT0 (ir_Instruction instruction)
{
	return ((struct sum *)instruction)->t0;
}

int ir_getSumT1 (ir_Instruction instruction)
{
	return ((struct sum *)instruction)->t1;
}

int ir_getSumT2 (ir_Instruction instruction)
{
	return ((struct sum *)instruction)->t2;
}

bool ir_isSum (ir_Instruction instruction)
{
	return instruction->vtable == &vtable;
}
