#include "ir.h"

struct ir_fn new_ir_fn(struct token id)
{
	return (struct ir_fn){
		.id = id,
	};
}

struct ir new_ir(size_t fn_arr_len, struct ir_fn *fn_arr)
{
	return (struct ir){
		.fn_arr_len = fn_arr_len,
		.fn_arr = fn_arr,
	};
}
