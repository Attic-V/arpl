#ifndef CST_H
#define CST_H

struct cst_cst;

struct cst_cst *cst_createEmpty (void);
struct cst_cst *cst_createNewline (void);
struct cst_cst *cst_createNumber (int value);
struct cst_cst *cst_createUnexpected (char c);

void cst_destroy (struct cst_cst *cst);
void cst_display (struct cst_cst *cst);

bool cst_isEmpty (struct cst_cst *cst);
bool cst_isNewline (struct cst_cst *cst);
bool cst_isNumber (struct cst_cst *cst);
bool cst_isUnexpected (struct cst_cst *cst);

#endif

