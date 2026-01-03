#include "generator.h"
#include "generator_internal.h"

#include <stdlib.h>

#include "ast.h"

static void emit
(struct instruction_instruction instruction, generator_Generator generator)
{
	if (generator->count == generator->capacity) {
		size_t size =
			(generator->capacity *= 2) *
			sizeof(*generator->instructions);
		generator->instructions =
			realloc(generator->instructions, size);
	}

	generator->instructions[generator->count++] = instruction;
}

static int getTemp (generator_Generator generator)
{
	return generator->nextTemp++;
}

static int transform (struct ast_ast *ast, generator_Generator generator);

static int transformNumber (struct ast_ast *ast, generator_Generator generator)
{
	int t0 = getTemp(generator);
	int value = ast->as.number.value;
	emit((struct instruction_instruction){
		.type = instruction_Immediate,
		.as.immediate.t0 = t0,
		.as.immediate.value = value,
	}, generator);
	return t0;
}

static int transformSum (struct ast_ast *ast, generator_Generator generator)
{
	int t0 = getTemp(generator);
	int t1 = transform(ast->as.sum.left, generator);
	int t2 = transform(ast->as.sum.right, generator);
	emit((struct instruction_instruction){
		.type = instruction_Sum,
		.as.sum.t0 = t0,
		.as.sum.t1 = t1,
		.as.sum.t2 = t2,
	}, generator);
	return t0;
}

static int transformDifference
(struct ast_ast *ast, generator_Generator generator)
{
	int t0 = getTemp(generator);
	int t1 = transform(ast->as.difference.left, generator);
	int t2 = transform(ast->as.difference.right, generator);
	emit((struct instruction_instruction){
		.type = instruction_Difference,
		.as.difference.t0 = t0,
		.as.difference.t1 = t1,
		.as.difference.t2 = t2,
	}, generator);
	return t0;
}

static int transformNegation
(struct ast_ast *ast, generator_Generator generator)
{
	int t0 = getTemp(generator);
	int t1 = transform(ast->as.negation.expression, generator);
	emit((struct instruction_instruction){
		.type = instruction_Negation,
		.as.negation.t0 = t0,
		.as.negation.t1 = t1,
	}, generator);
	return t0;
}

static int transformProduct
(struct ast_ast *ast, generator_Generator generator)
{
	int t0 = getTemp(generator);
	int t1 = transform(ast->as.product.left, generator);
	int t2 = transform(ast->as.product.right, generator);
	emit((struct instruction_instruction){
		.type = instruction_Product,
		.as.product.t0 = t0,
		.as.product.t1 = t1,
		.as.product.t2 = t2,
	}, generator);
	return t0;
}

static int transformExpressionStatement
(struct ast_ast *ast, generator_Generator generator)
{
	return transform(ast->as.expressionStatement.expression, generator);
}

static int transform (struct ast_ast *ast, generator_Generator generator)
{
	switch (ast->type) {
	case ast_Dud: return 0;
	case ast_Number: return transformNumber(ast, generator);
	case ast_Sum: return transformSum(ast, generator);
	case ast_Difference: return transformDifference(ast, generator);
	case ast_Negation: return transformNegation(ast, generator);
	case ast_Product: return transformProduct(ast, generator);
	case ast_ExpressionStatement:
		return transformExpressionStatement(ast, generator);
	}

	abort();
}

generator_Generator generator_create (parser_Parser parser)
{
	generator_Generator generator = malloc(sizeof(*generator));
	generator->parser = parser;
	generator->count = 0;
	generator->capacity = 1;
	generator->current = 0;
	generator->instructions =
		malloc(generator->capacity * sizeof(*generator->instructions));
	generator->nextTemp = 0;

	arena_Arena arena = arena_create();
	struct ast_ast *ast = parser_getAst(parser, arena);

	int t0 = transform(ast, generator);
	emit((struct instruction_instruction){
		.type = instruction_Ret,
		.as.ret.t0 = t0,
	}, generator);
	emit((struct instruction_instruction){
		.type = instruction_End,
	}, generator);

	arena_destroy(arena);

	return generator;
}
