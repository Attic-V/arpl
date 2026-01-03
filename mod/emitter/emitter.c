#include "emitter.h"
#include "emitter_internal.h"

#include <stdlib.h>

#include "arena.h"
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

static int emitExpression (struct ast_ast *ast, emitter_Emitter emitter);

static int emitNumber (struct ast_ast *ast, emitter_Emitter emitter)
{
	int t0 = getTemp(emitter);
	int value = ast->as.number.value;
	fprintf(emitter->stream, "int t%d = %d;\n", t0, value);
	return t0;
}

static int emitSum (struct ast_ast *ast, emitter_Emitter emitter)
{
	int t0 = getTemp(emitter);
	int t1 = emitExpression(ast->as.sum.left, emitter);
	int t2 = emitExpression(ast->as.sum.right, emitter);
	fprintf(emitter->stream, "int t%d = t%d + t%d;\n", t0, t1, t2);
	return t0;
}

static int emitDifference (struct ast_ast *ast, emitter_Emitter emitter)
{
	int t0 = getTemp(emitter);
	int t1 = emitExpression(ast->as.difference.left, emitter);
	int t2 = emitExpression(ast->as.difference.right, emitter);
	fprintf(emitter->stream, "int t%d = t%d - t%d;\n", t0, t1, t2);
	return t0;
}

static int emitNegation (struct ast_ast *ast, emitter_Emitter emitter)
{
	int t0 = getTemp(emitter);
	int t1 = emitExpression(ast->as.negation.expression, emitter);
	fprintf(emitter->stream, "int t%d = -t%d;\n", t0, t1);
	return t0;
}

static int emitProduct (struct ast_ast *ast, emitter_Emitter emitter)
{
	int t0 = getTemp(emitter);
	int t1 = emitExpression(ast->as.product.left, emitter);
	int t2 = emitExpression(ast->as.product.right, emitter);
	fprintf(emitter->stream, "int t%d = t%d * t%d;\n", t0, t1, t2);
	return t0;
}

static int emitExpression (struct ast_ast *ast, emitter_Emitter emitter)
{
	switch (ast->type) {
	case ast_Dud: return 0;
	case ast_Number: return emitNumber(ast, emitter);
	case ast_Sum: return emitSum(ast, emitter);
	case ast_Difference: return emitDifference(ast, emitter);
	case ast_Negation: return emitNegation(ast, emitter);
	case ast_Product: return emitProduct(ast, emitter);
	default:
	}

	abort();
}

static void emitExpressionStatement
(struct ast_ast *ast, emitter_Emitter emitter)
{
	emitExpression(ast->as.expressionStatement.expression, emitter);
}

static void emitStatement (struct ast_ast *ast, emitter_Emitter emitter)
{
	switch (ast->type) {
	case ast_ExpressionStatement:
		emitExpressionStatement(ast, emitter);
		return;
	default:
	}

	abort();
}

void emitter_emit (emitter_Emitter emitter)
{
	if (!emitter->stream) return;

	fputs("int main () {\n", emitter->stream);
	arena_Arena astArena = arena_create();

	struct ast_ast *ast = parser_getAst(emitter->parser, astArena);
	emitStatement(ast, emitter);
	fprintf(emitter->stream, "return t%d;\n", getTemp(emitter) - 1);

	arena_destroy(astArena);
	fputs("}\n", emitter->stream);
}
