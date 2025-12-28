#include <stdio.h>
#include <stdlib.h>

struct number {
	struct ssa_ssa base;
	int value;
};

static struct ssa_ssa *copy (struct ssa_ssa *self)
{
	struct number *this = (struct number *)self;
	return ssa_createNumber(this->value);
}

static void destroy (struct ssa_ssa *self)
{
	free(self);
}

static char *format (struct ssa_ssa *self)
{
	struct number *this = (struct number *)self;

	char *format = "SSA number: %d";
	int len = snprintf(NULL, 0, format, this->value);

	char *buf = malloc(len + 1);
	sprintf(buf, format, this->value);

	return buf;
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

struct ssa_ssa *ssa_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct ssa_ssa *)this;
}

bool ssa_isNumber (struct ssa_ssa *ssa)
{
	return ssa->vtable == &vtable;
}

int ssa_getNumberValue (struct ssa_ssa *ssa)
{
	return ((struct number *)ssa)->value;
}
