#include <stdio.h>
#include <stdlib.h>

struct number {
	struct mir_mir base;
	int value;
};

static struct mir_mir *copy (struct mir_mir *self)
{
	struct number *this = (struct number *)self;
	return mir_createNumber(this->value);
}

static void destroy (struct mir_mir *self)
{
	free(self);
}

static char *format (struct mir_mir *self)
{
	struct number *this = (struct number *)self;

	char *format = "MIR number: %d";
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

struct mir_mir *mir_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct mir_mir *)this;
}

bool mir_isNumber (struct mir_mir *mir)
{
	return mir->vtable == &vtable;
}

int mir_getNumberValue (struct mir_mir *mir)
{
	return ((struct number *)mir)->value;
}
