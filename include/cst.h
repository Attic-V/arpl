#ifndef CST_H
#define CST_H

enum cst_type {
	cst_type_empty,
	cst_type_newline,
	cst_type_number,
	cst_type_unexpected,
};

struct cst_cst {
	enum cst_type type;
	union {
		struct {
			int value;
		} number;
		struct {
			char c;
		} unexpected;
	} as;
};

struct cst_cst *cst_createEmpty (void);
struct cst_cst *cst_createNewline (void);
struct cst_cst *cst_createNumber (int value);
struct cst_cst *cst_createUnexpected (char c);
void cst_destroy (struct cst_cst *cst);
void cst_display (struct cst_cst *cst);

#endif

