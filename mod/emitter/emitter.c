#include "emitter.h"
#include "emitter_internal.h"

#include <stdlib.h>

#include "ast.h"

emitter_Emitter emitter_create (parser_Parser parser)
{
	emitter_Emitter emitter = malloc(sizeof(struct emitter_emitter));
	emitter->parser = parser;
	emitter->stream = NULL;
	emitter->nextTemp = 0;
	return emitter;
}

void emitter_destroy (emitter_Emitter emitter)
{
	parser_destroy(emitter->parser);
	free(emitter);
}

void emitter_setTarget (emitter_Emitter emitter, FILE *stream)
{
	emitter->stream = stream;
}

static int getTemp (emitter_Emitter emitter)
{
	return emitter->nextTemp++;
}

static int emit (ast_Ast ast, emitter_Emitter emitter)
{
	if (ast_isNumber(ast)) {
		int t0 = getTemp(emitter);
		int value = ast_getNumberValue(ast);
		fprintf(emitter->stream, "int t%d = %d;\n", t0, value);
		return t0;
	}
	if (ast_isSum(ast)) {
		int t0 = getTemp(emitter);
		int t1 = emit(ast_getSumLeft(ast), emitter);
		int t2 = emit(ast_getSumRight(ast), emitter);
		fprintf(emitter->stream, "int t%d = t%d + t%d;\n", t0, t1, t2);
		return t0;
	}

	abort();
}

void emitter_emit (emitter_Emitter emitter)
{
	if (!emitter->stream) return;

	fputs("int main () {\n", emitter->stream);
	ast_Ast ast = parser_getAst(emitter->parser);
	int t0 = emit(ast, emitter);
	fprintf(emitter->stream, "return t%d;\n", t0);
	ast_destroy(ast);
	fputs("}\n", emitter->stream);
}
