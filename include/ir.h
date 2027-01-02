#ifndef ir_h
#define ir_h

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "symbol_table.h"
#include "token.h"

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

struct ir_vref {
	size_t uid;
};

struct ir_vref new_ir_vref(size_t uid);

enum ir_push_type {
	ir_push_imm,
	ir_push_vref,
};

struct ir_push {
	enum ir_push_type type;
	union {
		struct ir_imm imm;
		struct ir_vref vref;
	};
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

struct ir_label {
	int id;
};

struct ir_not {
	char _;
};

struct ir_jmp {
	int label_id;
};

struct ir_jmpif {
	int label_id;
};

enum ir_ins_type {
	ir_add,
	ir_mul,
	ir_pop,
	ir_label,
	ir_not,
	ir_jmp,
	ir_jmpif,
	ir_push,
};

struct ir_ins {
	enum ir_ins_type type;
	union {
		struct ir_add add;
		struct ir_mul mul;
		struct ir_pop pop;
		struct ir_label label;
		struct ir_not not;
		struct ir_jmp jmp;
		struct ir_jmpif jmpif;
		struct ir_push push;
	};
};

struct ir_ins new_ir_add(void);
struct ir_ins new_ir_mul(void);
struct ir_ins new_ir_pop(void);
struct ir_ins new_ir_label(void);
struct ir_ins new_ir_not(void);
struct ir_ins new_ir_jmp(struct ir_ins label);
struct ir_ins new_ir_jmpif(struct ir_ins label);
struct ir_ins new_ir_push_imm(struct ir_imm imm);
struct ir_ins new_ir_push_vref(struct ir_vref vref);

struct ir_fn {
	struct ir_ins *ins_arr;
	size_t ins_arr_len;
	struct token id_token;
	struct symbol *local_arr;
	size_t local_arr_len;
	struct dtype *signature;
	struct symbol *param_arr;
	size_t param_arr_len;
};

struct ir_fn new_ir_fn(
	struct ir_ins *ins_arr, size_t ins_arr_len,
	struct token id_token,
	struct symbol *local_arr, size_t local_arr_len,
	struct symbol *param_arr, size_t param_arr_len,
	struct dtype *signature
);

struct ir {
	struct ir_fn *fn_arr;
	size_t fn_arr_len;
};

struct ir new_ir(struct ir_fn *fn_arr, size_t fn_arr_len);

#endif
