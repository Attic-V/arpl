#include <stdarg.h>
#include <stdio.h>

#include "ir_debug.h"

static char *debug_path = "debug.ir";
static FILE *debug_fp;

static void visit_dtype(struct dtype *dtype);

static void emit(char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);

	vfprintf(debug_fp, fmt, ap);

	va_end(ap);
}

static void visit_dtype_fn(struct dtype_fn fn)
{
	emit("fn(");
	for (size_t i = 0; i < fn.param_type_arr_len; i++) {
		visit_dtype(fn.param_type_arr[i]);
		if (i < fn.param_type_arr_len - 1) emit(", ");
	}
	emit(") ");
	visit_dtype(fn.return_type);
}

static void visit_dtype(struct dtype *dtype)
{
	switch (dtype->type) {
	case dtype_ulong: emit("ulong"); break;
	case dtype_bool: emit("bool"); break;
	case dtype_fn: visit_dtype_fn(dtype->fn); break;
	}
}

static void visit_imm(struct ir_imm imm)
{
	emit("imm ");

	switch (imm.type) {
	case ir_ulong:
		emit("ulong %llu", imm.ulong_);
		break;
	case ir_bool:
		emit("bool %s", imm.bool_ ? "true" : "false");
		break;
	}
}

static void visit_vref(struct ir_vref vref)
{
	emit("vref %zu", vref.uid);
}

static void visit_add(struct ir_add add)
{
	(void)add;
	emit("add\n");
}

static void visit_mul(struct ir_mul mul)
{
	(void)mul;
	emit("mul\n");
}

static void visit_pop(struct ir_pop pop)
{
	(void)pop;
	emit("pop\n");
}

static void visit_label(struct ir_label label)
{
	emit(".%d\n", label.id);
}

static void visit_not(struct ir_not not)
{
	(void)not;
	emit("not\n");
}

static void visit_jmp(struct ir_jmp jmp)
{
	emit("jmp %d\n", jmp.label_id);
}

static void visit_jmpif(struct ir_jmpif jmpif)
{
	emit("jmpif %d\n", jmpif.label_id);
}

static void visit_push(struct ir_push push)
{
	emit("push ");
	switch (push.type) {
	case ir_push_imm: visit_imm(push.imm); break;
	case ir_push_vref: visit_vref(push.vref); break;
	}
	emit("\n");
}

static void visit_ins(struct ir_ins ins)
{
	if (ins.type != ir_label) {
		emit("\t");
	}

	switch (ins.type) {
	case ir_add: visit_add(ins.add); break;
	case ir_mul: visit_mul(ins.mul); break;
	case ir_pop: visit_pop(ins.pop); break;
	case ir_label: visit_label(ins.label); break;
	case ir_not: visit_not(ins.not); break;
	case ir_jmp: visit_jmp(ins.jmp); break;
	case ir_jmpif: visit_jmpif(ins.jmpif); break;
	case ir_push: visit_push(ins.push); break;
	}
}

static void visit_fn(struct ir_fn fn)
{
	emit("%.*s: ", fn.id_token.len, fn.id_token.lexeme);
	visit_dtype(fn.signature);
	emit("\n");

	emit("{param}[");
	for (size_t i = 0; i < fn.param_arr_len; i++) {
		emit("%d ", fn.param_arr[i].uid);
		visit_dtype(fn.param_arr[i].dtype);
		if (i < fn.param_arr_len - 1) emit(", ");
	}
	emit("]\n");

	emit("{local}[");
	for (size_t i = 0; i < fn.local_arr_len; i++) {
		emit("%d ", fn.local_arr[i].uid);
		visit_dtype(fn.local_arr[i].dtype);
		if (i < fn.local_arr_len - 1) emit(", ");
	}
	emit("]\n");

	for (size_t i = 0; i < fn.ins_arr_len; i++) {
		visit_ins(fn.ins_arr[i]);
	}

	emit("\n");
}

static void visit_ir(struct ir ir)
{
	for (size_t i = 0; i < ir.fn_arr_len; i++) {
		visit_fn(ir.fn_arr[i]);
	}
}

void debug_ir(struct ir ir)
{
	remove(debug_path);
	debug_fp = fopen(debug_path, "a");

	visit_ir(ir);

	fclose(debug_fp);
}
