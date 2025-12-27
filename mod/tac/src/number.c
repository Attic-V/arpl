#include <stdio.h>
#include <stdlib.h>

struct number {
	struct tac_tac base;
	int value;
};

static struct tac_tac *copy (struct tac_tac *self)
{
	struct number *this = (struct number *)self;
	return tac_createNumber(this->value);
}

static void destroy (struct tac_tac *self)
{
	free(self);
}

static char *format (struct tac_tac *self)
{
	struct number *this = (struct number *)self;

	char *format = "TAC number: %d";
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

struct tac_tac *tac_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct tac_tac *)this;
}

bool tac_isNumber (struct tac_tac *tac)
{
	return tac->vtable == &vtable;
}

int tac_getNumberValue (struct tac_tac *tac)
{
	return ((struct number *)tac)->value;
}
