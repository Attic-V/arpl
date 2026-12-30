#include "ir.h"

static struct ir_ins new_ins(enum ir_ins_type type)
{
	return (struct ir_ins){
		.type = type,
	};
}

static struct ir_ins new_imm(enum ir_imm_type type)
{
	struct ir_ins ins = new_ins(ir_imm);
	ins.imm.type = type;
	return ins;
}

struct ir_ins new_ir_imm_ulong(uint64_t val)
{
	struct ir_ins ins = new_imm(ir_ulong);
	ins.imm.ulong_ = val;
	return ins;
}

struct ir_ins new_ir_imm_bool(bool val)
{
	struct ir_ins ins = new_imm(ir_bool);
	ins.imm.bool_ = val;
	return ins;
}

struct ir_ins new_ir_not(void)
{
	return new_ins(ir_not);
}

struct ir_ins new_ir_jmp(struct ir_ins label)
{
	struct ir_ins ins = new_ins(ir_jmp);
	ins.jmp.label_id = label.label.id;
	return ins;
}

struct ir_ins new_ir_jmpif(struct ir_ins label)
{
	struct ir_ins ins = new_ins(ir_jmpif);
	ins.jmpif.label_id = label.label.id;
	return ins;
}

struct ir_ins new_ir_label(void)
{
	static int id = 0;

	struct ir_ins ins = new_ins(ir_label);
	ins.label.id = id++;
	return ins;
}

struct ir_ins new_ir_mul(void)
{
	return new_ins(ir_mul);
}

struct ir_ins new_ir_add(void)
{
	struct ir_ins ins = new_ins(ir_add);
	return ins;
}

struct ir_ins new_ir_pop(void)
{
	struct ir_ins ins = new_ins(ir_pop);
	return ins;
}

struct ir_ins new_ir_push(size_t uid)
{
	struct ir_ins ins = new_ins(ir_push);
	ins.push.uid = uid;
	return ins;
}

struct ir_fn new_ir_fn(
	struct ir_ins *ins_arr, size_t ins_arr_len,
	struct token id_token,
	struct symbol *local_arr, size_t local_arr_len,
	struct symbol *param_arr, size_t param_arr_len,
	struct dtype *signature
)
{
	return (struct ir_fn){
		.ins_arr = ins_arr,
		.ins_arr_len = ins_arr_len,
		.id_token = id_token,
		.local_arr = local_arr,
		.local_arr_len = local_arr_len,
		.signature = signature,
		.param_arr = param_arr,
		.param_arr_len = param_arr_len,
	};
}

struct ir new_ir(struct ir_fn *fn_arr, size_t fn_arr_len)
{
	return (struct ir){
		.fn_arr = fn_arr,
		.fn_arr_len = fn_arr_len,
	};
}
