#include "irgen.h"
#include "irgen_internal.h"

#include <stdlib.h>

#include "ast.h"

static int getId (irgen_Generator generator)
{
	return ++generator->nextId;
}

static void append (ir_Instruction instruction, irgen_Generator generator)
{
	generator->instructions = realloc(
		generator->instructions,
		sizeof(ir_Instruction) * ++generator->irCount
	);
	generator->instructions[generator->irCount - 1] = instruction;
}

static int transform (ast_Ast ast, irgen_Generator generator)
{
	ir_Instruction instruction;

	if (ast_isNumber(ast)) {
		int value = ast_getNumberValue(ast);
		instruction = ir_createImmediate(getId(generator), value);
	}
	if (ast_isSum(ast)) {
		int t1 = transform(ast_getSumLeft(ast), generator);
		int t2 = transform(ast_getSumRight(ast), generator);
		instruction = ir_createSum(getId(generator), t1, t2);
	}

	append(instruction, generator);
	return ir_getId(instruction);
}

static void generate (irgen_Generator generator)
{
	ast_Ast ast = parser_getAst(generator->parser);

	int final = transform(ast, generator);
	ir_Instruction instruction = ir_createOutput(getId(generator), final);
	append(instruction, generator);

	ast_destroy(ast);
}

irgen_Generator irgen_createGenerator (parser_Parser parser)
{
	irgen_Generator generator = malloc(sizeof(struct irgen_generator));
	generator->parser = parser;

	generator->nextId = 0;
	generator->instructions = malloc(sizeof(void *));
	generator->irCount = 0;
	generator->irCurrent = 0;

	generate(generator);

	return generator;
}

void irgen_destroyGenerator (irgen_Generator generator)
{
	parser_destroy(generator->parser);
	free(generator->instructions);
	free(generator);
}

bool irgen_hasInstruction (irgen_Generator generator)
{
	return generator->irCurrent < generator->irCount;
}

ir_Instruction irgen_getInstruction (irgen_Generator generator)
{
	return generator->instructions[generator->irCurrent++];
}
