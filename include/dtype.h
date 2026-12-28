#ifndef dtype_h
#define dtype_h

struct dtype_fn {
	struct dtype *return_type;
};

enum dtype_type {
	dtype_ulong,
	dtype_bool,
	dtype_fn,
};

struct dtype {
	enum dtype_type type;
	union {
		struct dtype_fn fn;
	};
};

struct dtype *new_dtype_ulong(void);
struct dtype *new_dtype_bool(void);
struct dtype *new_dtype_fn(struct dtype *return_type);

#endif
