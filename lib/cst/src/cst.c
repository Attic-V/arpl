#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct vtable emptyVtable = {
	.destroy = emptyDestroy,
	.display = emptyDisplay,
};

struct vtable newlineVtable = {
	.destroy = newlineDestroy,
	.display = newlineDisplay,
};

struct vtable numberVtable = {
	.destroy = numberDestroy,
	.display = numberDisplay,
};

struct vtable unexpectedVtable = {
	.destroy = unexpectedDestroy,
	.display = unexpectedDisplay,
};

struct cst_cst *cst_createEmpty (void)
{
	struct empty *this = malloc(sizeof(struct empty));
	this->base.vtable = &emptyVtable;
	return (struct cst_cst *)this;
}

struct cst_cst *cst_createNewline (void)
{
	struct newline *this = malloc(sizeof(struct newline));
	this->base.vtable = &newlineVtable;
	return (struct cst_cst *)this;
}

struct cst_cst *cst_createNumber (int value)
{
	struct number *this = malloc(sizeof(struct number));
	this->base.vtable = &numberVtable;
	this->value = value;
	return (struct cst_cst *)this;
}

struct cst_cst *cst_createUnexpected (char c)
{
	struct unexpected *this = malloc(sizeof(struct unexpected));
	this->base.vtable = &unexpectedVtable;
	this->c = c;
	return (struct cst_cst *)this;
}

void cst_destroy (struct cst_cst *cst)
{
	cst->vtable->destroy(cst);
}

void cst_display (struct cst_cst *cst)
{
	cst->vtable->display(cst);
}

bool cst_isEmpty (struct cst_cst *cst)
{
	return cst->vtable == &emptyVtable;
}

bool cst_isNewline (struct cst_cst *cst)
{
	return cst->vtable == &newlineVtable;
}

bool cst_isNumber (struct cst_cst *cst)
{
	return cst->vtable == &numberVtable;
}

bool cst_isUnexpected (struct cst_cst *cst)
{
	return cst->vtable == &unexpectedVtable;
}
