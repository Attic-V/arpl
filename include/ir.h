#ifndef ir_h
#define ir_h

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum ir_imm_type {
	ir_ulong,
	ir_bool,
};

struct ir_imm {
	enum ir_imm_type type;
	union {
		uint64_t ulong_;
		bool bool_;
	};
};

struct ir_imm new_ir_imm_ulong(uint64_t val);
struct ir_imm new_ir_imm_bool(bool val);

struct ir_push {
	struct ir_imm imm;
};

struct ir_add {
	char _;
};

struct ir_mul {
	char _;
};

struct ir_pop {
	char _;
};

enum ir_ins_type {
	ir_push,
	ir_add,
	ir_mul,
	ir_pop,
};

struct ir_ins {
	enum ir_ins_type type;
	union {
		struct ir_push push;
		struct ir_add add;
		struct ir_mul mul;
		struct ir_pop pop;
	};
};

struct ir_ins new_ir_push(struct ir_imm imm);
struct ir_ins new_ir_add(void);
struct ir_ins new_ir_mul(void);
struct ir_ins new_ir_pop(void);

struct ir {
	struct ir_ins *ins_arr;
	size_t ins_arr_len;
};

struct ir new_ir(struct ir_ins *ins_arr, size_t ins_arr_len);

#endif
