#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct cst_cst *cst_createEmpty (void)
{
	struct cst_cst *cst = malloc(sizeof(struct cst_cst));
	cst->type = cst_type_empty;
	return cst;
}

struct cst_cst *cst_createNewline (void)
{
	struct cst_cst *cst = malloc(sizeof(struct cst_cst));
	cst->type = cst_type_newline;
	return cst;
}

struct cst_cst *cst_createNumber (int value)
{
	struct cst_cst *cst = malloc(sizeof(struct cst_cst));
	cst->type = cst_type_number;
	cst->as.number.value = value;
	return cst;
}

struct cst_cst *cst_createUnexpected (char c)
{
	struct cst_cst *cst = malloc(sizeof(struct cst_cst));
	cst->type = cst_type_unexpected;
	cst->as.unexpected.c = c;
	return cst;
}

void cst_destroy (struct cst_cst *cst)
{
	free(cst);
}

void cst_display (struct cst_cst *cst)
{
	switch (cst->type) {
	case cst_type_empty:
		printf("cst empty\n");
		break;
	case cst_type_newline:
		printf("cst newline\n");
		break;
	case cst_type_number:
		printf("cst number %d\n", cst->as.number.value);
		break;
	case cst_type_unexpected:
		printf("cst unexpected %c\n", cst->as.unexpected.c);
		break;
	}
}

