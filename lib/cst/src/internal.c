#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

void emptyDestroy (struct cst_cst *self)
{
	free(self);
}

void emptyDisplay (struct cst_cst *self)
{
	(void)self;
	printf("<empty>\n");
}

void newlineDestroy (struct cst_cst *self)
{
	free(self);
}

void newlineDisplay (struct cst_cst *self)
{
	(void)self;
	printf("<newline>\n");
}

void numberDestroy (struct cst_cst *self)
{
	free(self);
}

void numberDisplay (struct cst_cst *self)
{
	struct number *this = (struct number *)self;
	printf("<number> %d\n", this->value);
}

void unexpectedDestroy (struct cst_cst *self)
{
	free(self);
}

void unexpectedDisplay (struct cst_cst *self)
{
	struct unexpected *this = (struct unexpected *)self;
	printf("<unexpected> %c\n", this->c);
}
