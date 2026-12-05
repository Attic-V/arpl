#ifndef ir_h
#define ir_h

#include <stddef.h>
#include <stdint.h>

struct ir_push {
	uint64_t value;
};

enum ir_ins_type {
	ir_push,
};

struct ir_ins {
	enum ir_ins_type type;
	union {
		struct ir_push push;
	};
};

struct ir {
	struct ir_ins *ins_arr;
	size_t ins_arr_len;
};

struct ir_ins new_ir_push(uint64_t value);
struct ir new_ir(struct ir_ins *ins_arr, size_t ins_arr_len);

#endif
