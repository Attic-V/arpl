#include "emitter.h"
#include "emitter_internal.h"

static void emit (struct instruction_instruction instruction, FILE *stream)
{
	switch (instruction.type) {
	case instruction_End: return;
	case instruction_Immediate:
		fprintf(stream, "int t%d = %d;\n"
			, instruction.as.immediate.t0
			, instruction.as.immediate.value
		); return;
	case instruction_Ret:
		fprintf(stream, "return t%d;\n"
			, instruction.as.ret.t0
		); return;
	case instruction_Sum:
		fprintf(stream, "int t%d = t%d + t%d;\n"
			, instruction.as.sum.t0
			, instruction.as.sum.t1
			, instruction.as.sum.t2
		); return;
	case instruction_Difference:
		fprintf(stream, "int t%d = t%d - t%d;\n"
			, instruction.as.difference.t0
			, instruction.as.difference.t1
			, instruction.as.difference.t2
		); return;
	case instruction_Product:
		fprintf(stream, "int t%d = t%d * t%d;\n"
			, instruction.as.product.t0
			, instruction.as.product.t1
			, instruction.as.product.t2
		); return;
	case instruction_Negation:
		fprintf(stream, "int t%d = -t%d;\n"
			, instruction.as.negation.t0
			, instruction.as.negation.t1
		); return;
	}
}

void emitter_emit (emitter_Emitter emitter)
{
	if (!emitter->stream) return;

	fputs("int main () {\n", emitter->stream);

	for (
		struct instruction_instruction instruction =
			generator_getInstruction(emitter->generator);
		instruction.type != instruction_End;
		instruction = generator_getInstruction(emitter->generator)
	) {
		emit(instruction, emitter->stream);
	}

	fputs("}\n", emitter->stream);
}
