#include <stdarg.h>
#include <stdio.h>

#include "ir_debug.h"

static char *debug_path = "debug.ir";
static FILE *debug_fp;

static void emit(char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);

	vfprintf(debug_fp, fmt, ap);

	va_end(ap);
}

static void visit_fn(struct ir_fn fn)
{
	emit("%.*s\n", fn.id.len, fn.id.lexeme);
}

void debug_ir(struct ir ir)
{
	remove(debug_path);
	debug_fp = fopen(debug_path, "a");

	for (size_t i = 0; i < ir.fn_arr_len; i++) {
		visit_fn(ir.fn_arr[i]);
	}

	fclose(debug_fp);
}
