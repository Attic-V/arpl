#ifndef dtype_h
#define dtype_h

enum dtype_type {
	dtype_ulong,
	dtype_bool,
};

struct dtype {
	enum dtype_type type;
};

struct dtype *new_dtype_ulong(void);
struct dtype *new_dtype_bool(void);

#endif
