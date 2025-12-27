#ifndef CST_API_H
#define CST_API_H

#include "token.h"

struct cst_cst;

struct cst_cst *cst_createNumberLiteral (struct token_token *token);
struct cst_cst *cst_createUnexpectedToken (struct token_token *token);

struct cst_cst *cst_copy (struct cst_cst *cst);

void cst_destroy (struct cst_cst *cst);
void cst_display (struct cst_cst *cst);
char *cst_format (struct cst_cst *cst);

bool cst_isNumberLiteral (struct cst_cst *cst);
bool cst_isUnexpectedToken (struct cst_cst *cst);

int cst_getNumberLiteralValue (struct cst_cst *cst);

#endif
