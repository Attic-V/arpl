#include <stdlib.h>

#include "dtype.h"

static struct dtype *new(enum dtype_type type)
{
	struct dtype *dtype = malloc(sizeof(*dtype));
	dtype->type = type;
	return dtype;
}

struct dtype *new_dtype_ulong(void)
{
	return new(dtype_ulong);
}

struct dtype *new_dtype_bool(void)
{
	return new(dtype_bool);
}

struct dtype *new_dtype_fn(
	struct dtype **param_type_arr, size_t param_type_arr_len,
	struct dtype *return_type
)
{
	struct dtype *t = new(dtype_fn);
	t->fn.param_type_arr = param_type_arr;
	t->fn.param_type_arr_len = param_type_arr_len;
	t->fn.return_type = return_type;
	return t;
}
