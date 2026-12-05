#include "ir.h"

static struct ir_ins new_ins(enum ir_ins_type type)
{
	return (struct ir_ins){
		.type = type,
	};
}

struct ir_ins new_ir_push(uint64_t value)
{
	struct ir_ins ins = new_ins(ir_push);
	ins.push.value = value;
	return ins;
}

struct ir_ins new_ir_add(void)
{
	struct ir_ins ins = new_ins(ir_add);
	return ins;
}

struct ir new_ir(struct ir_ins *ins_arr, size_t ins_arr_len)
{
	return (struct ir){
		.ins_arr = ins_arr,
		.ins_arr_len = ins_arr_len,
	};
}
