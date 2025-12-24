#ifndef CST_INTERNAL_H
#define CST_INTERNAL_H

#include "cst.h"

struct vtable {
	void (*destroy)(struct cst_cst *self);
	void (*display)(struct cst_cst *self);
};

struct cst_cst {
	struct vtable *vtable;
};

struct empty {
	struct cst_cst base;
};

struct newline {
	struct cst_cst base;
};

struct number {
	struct cst_cst base;
	int value;
};

struct unexpected {
	struct cst_cst base;
	char c;
};

void emptyDestroy (struct cst_cst *self);
void emptyDisplay (struct cst_cst *self);

void newlineDestroy (struct cst_cst *self);
void newlineDisplay (struct cst_cst *self);

void numberDestroy (struct cst_cst *self);
void numberDisplay (struct cst_cst *self);

void unexpectedDestroy (struct cst_cst *self);
void unexpectedDisplay (struct cst_cst *self);

#endif

