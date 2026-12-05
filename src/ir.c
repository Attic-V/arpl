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

struct ir new_ir(struct ir_ins ins)
{
	return (struct ir){
		.ins = ins,
	};
}
