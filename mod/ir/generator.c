#include "ir.h"
#include "ir_internal.h"

#include <stdlib.h>

#include "ast.h"

static int getTemp (ir_Generator generator)
{
	return generator->nextTemp++;
}

static void append (ir_Instruction instruction, ir_Generator generator)
{
	generator->instructions = realloc(
		generator->instructions,
		sizeof(ir_Instruction) * ++generator->irCount
	);
	generator->instructions[generator->irCount - 1] = instruction;
}

static int transform (ast_Ast ast, ir_Generator generator)
{
	int t0 = getTemp(generator);
	ir_Instruction instruction;

	if (ast_isNumber(ast)) {
		int value = ast_getNumberValue(ast);
		instruction = ir_createImmediate(t0, value);
	}
	if (ast_isSum(ast)) {
		int t1 = transform(ast_getSumLeft(ast), generator);
		int t2 = transform(ast_getSumRight(ast), generator);
		instruction = ir_createSum(t0, t1, t2);
	}

	append(instruction, generator);
	return t0;
}

static void generate (ir_Generator generator)
{
	ast_Ast ast = parser_getAst(generator->parser);

	int t0 = transform(ast, generator);
	ir_Instruction instruction = ir_createOutput(t0);
	append(instruction, generator);

	ast_destroy(ast);
}

ir_Generator ir_createGenerator (parser_Parser parser)
{
	ir_Generator generator = malloc(sizeof(struct ir_generator));
	generator->parser = parser;

	generator->nextTemp = 0;
	generator->instructions = malloc(sizeof(void *));
	generator->irCount = 0;
	generator->irCurrent = 0;

	generate(generator);

	return generator;
}

void ir_destroyGenerator (ir_Generator generator)
{
	parser_destroy(generator->parser);
	free(generator->instructions);
	free(generator);
}

bool ir_hasInstruction (ir_Generator generator)
{
	return generator->irCurrent < generator->irCount;
}

ir_Instruction ir_getInstruction (ir_Generator generator)
{
	return generator->instructions[generator->irCurrent++];
}
