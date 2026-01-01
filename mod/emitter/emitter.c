#include "emitter.h"
#include "emitter_internal.h"

#include <stdlib.h>

#include "ast.h"
#include "ir.h"

emitter_Emitter emitter_create (irgen_Generator generator)
{
	emitter_Emitter emitter = malloc(sizeof(struct emitter_emitter));
	emitter->generator = generator;
	emitter->stream = NULL;
	return emitter;
}

void emitter_destroy (emitter_Emitter emitter)
{
	irgen_destroyGenerator(emitter->generator);
	free(emitter);
}

void emitter_setTarget (emitter_Emitter emitter, FILE *stream)
{
	emitter->stream = stream;
}

static void emitImmediate (ir_Instruction instruction, FILE *stream)
{
	int t0 = ir_getImmediateT0(instruction);
	int v = ir_getImmediateValue(instruction);
	fprintf(stream, "int t%d = %d;\n", t0, v);
}

static void emitSum (ir_Instruction instruction, FILE *stream)
{
	int t0 = ir_getSumT0(instruction);
	int t1 = ir_getSumT1(instruction);
	int t2 = ir_getSumT2(instruction);
	fprintf(stream, "int t%d = t%d + t%d;\n", t0, t1, t2);
}

static void emitOutput (ir_Instruction instruction, FILE *stream)
{
	int t0 = ir_getOutputT0(instruction);
	fprintf(stream, "return t%d;\n", t0);
}

static void emit (ir_Instruction instruction, FILE *stream)
{
	if (ir_isImmediate(instruction)) {
		emitImmediate(instruction, stream);
		return;
	}
	if (ir_isSum(instruction)) {
		emitSum(instruction, stream);
		return;
	}
	if (ir_isOutput(instruction)) {
		emitOutput(instruction, stream);
		return;
	}
}

void emitter_emit (emitter_Emitter emitter)
{
	if (!emitter->stream) return;

	fputs("int main () {\n", emitter->stream);
	while (irgen_hasInstruction(emitter->generator)) {
		ir_Instruction instruction =
			irgen_getInstruction(emitter->generator);

		emit(instruction, emitter->stream);

		ir_destroyInstruction(instruction);
	}
	fputs("}\n", emitter->stream);
}
