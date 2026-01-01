#include "generator.h"
#include "generator_internal.h"

#include <stdlib.h>

#include "ast.h"

generator_Generator generator_create (parser_Parser parser)
{
	generator_Generator generator =
		malloc(sizeof(struct generator_generator));
	generator->parser = parser;
	generator->stream = NULL;
	return generator;
}

void generator_destroy (generator_Generator generator)
{
	parser_destroy(generator->parser);
	free(generator);
}

void generator_setTarget (generator_Generator generator, FILE *stream)
{
	generator->stream = stream;
}

void generator_generate (generator_Generator generator)
{
	if (!generator->stream) return;

	ast_Ast ast = parser_getAst(generator->parser);
	if (!ast) return;

	if (ast_isNumber(ast)) {
		int value = ast_getNumberValue(ast);
		ast_destroy(ast);

		fputs("int main () {\n", generator->stream);
		fprintf(generator->stream, "return %d;\n", value);
		fputs("}\n", generator->stream);

		return;
	}

	ast_destroy(ast);
	abort();
}
