#include <stdio.h>
#include <stdlib.h>

struct number {
	struct hir_hir base;
	int value;
};

static struct hir_hir *copy (struct hir_hir *self)
{
	struct number *this = (struct number *)self;
	return hir_createNumber(this->value);
}

static void destroy (struct hir_hir *self)
{
	free(self);
}

static char *format (struct hir_hir *self)
{
	struct number *this = (struct number *)self;

	char *format = "HIR number: %d";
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

struct hir_hir *hir_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &vtable;
	this->value = value;
	return (struct hir_hir *)this;
}

bool hir_isNumber (struct hir_hir *hir)
{
	return hir->vtable == &vtable;
}

int hir_getNumberValue (struct hir_hir *hir)
{
	return ((struct number *)hir)->value;
}
