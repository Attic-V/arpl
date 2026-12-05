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
