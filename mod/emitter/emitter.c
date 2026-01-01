#include "emitter.h"
#include "emitter_internal.h"

#include <stdlib.h>

#include "ast.h"

emitter_Emitter emitter_create (parser_Parser parser)
{
	emitter_Emitter emitter = malloc(sizeof(struct emitter_emitter));
	emitter->parser = parser;
	emitter->stream = NULL;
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

static void emit (ast_Ast ast, FILE *stream);

static void emitNumber (ast_Ast ast, FILE *stream)
{
	fprintf(stream, "%d", ast_getNumberValue(ast));
}

static void emitSum (ast_Ast ast, FILE *stream)
{
	emit(ast_getSumLeft(ast), stream);
	fputs(" + ", stream);
	emit(ast_getSumRight(ast), stream);
}

static void emit (ast_Ast ast, FILE *stream)
{
	if (ast_isNumber(ast)) {
		emitNumber(ast, stream);
	}
	if (ast_isSum(ast)) {
		fputs("(", stream);
		emitSum(ast, stream);
		fputs(")", stream);
	}
}

void emitter_emit (emitter_Emitter emitter)
{
	if (!emitter->stream) return;

	ast_Ast ast = parser_getAst(emitter->parser);
	if (!ast) return;

	fputs("int main () {\n\treturn ", emitter->stream);
	emit(ast, emitter->stream);
	fputs(";\n}\n", emitter->stream);

	ast_destroy(ast);
}
