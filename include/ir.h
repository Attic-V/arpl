#ifndef ir_h
#define ir_h

#include <stddef.h>

#include "token.h"

struct ir_fn {
	struct token id;
};

struct ir {
	size_t fn_arr_len;
	struct ir_fn *fn_arr;
};

struct ir_fn new_ir_fn(struct token id);
struct ir new_ir(size_t fn_arr_len, struct ir_fn *fn_arr);

#endif
