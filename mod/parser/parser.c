#include "parser.h"
#include "parser_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "arena.h"
#include "ast.h"
#include "token.h"

parser_Parser parser_create (scanner_Scanner scanner)
{
	parser_Parser parser = malloc(sizeof(*parser));
	parser->scanner = scanner;
	return parser;
}

void parser_destroy (parser_Parser parser)
{
	scanner_destroy(parser->scanner);
	free(parser);
}

static void unexpect (struct token_token token, enum token_type expected)
{
	if (token.type == token_Eof) {
		fputs("EOF: unexpected end of file\n", stderr);
		return;
	}

	fprintf(stderr, "%d:%d: expected %s, encountered '%.*s'\n",
		token.row, token.col,
		token_getTypeLabel(expected),
		token.length, token.lexeme
	);
}

static struct ast_ast *getNumber (parser_Parser parser)
{
	struct token_token token = scanner_getToken(parser->scanner);

	if (token.type != token_Number) {
		unexpect(token, token_Number);

		return ast_initDud(parser->arena, token_Number, token.type);
	}

	char *buf = malloc(token.length + 1);
	sprintf(buf, "%.*s", token.length, token.lexeme);
	int value = atoi(buf);
	free(buf);

	return ast_initNumber(parser->arena, value);
}

static struct ast_ast *getNegation (parser_Parser parser)
{
	struct token_token token = scanner_peekToken(parser->scanner);
	if (token.type != token_Minus) {
		return getNumber(parser);
	}

	scanner_getToken(parser->scanner);
	return ast_initNegation(parser->arena, getNumber(parser));
}

static struct ast_ast *getProduct (parser_Parser parser)
{
	struct ast_ast *left = getNegation(parser);

	if (scanner_peekToken(parser->scanner).type == token_Star) {
		scanner_getToken(parser->scanner);

		struct ast_ast *right = getProduct(parser);
		left = ast_initProduct(parser->arena, left, right);
	}

	return left;
}

static struct ast_ast *getSum (parser_Parser parser)
{
	struct ast_ast *left = getProduct(parser);

	for (
		struct token_token token = scanner_peekToken(parser->scanner);
		token.type == token_Plus || token.type == token_Minus;
		token = scanner_peekToken(parser->scanner)
	) {
		scanner_getToken(parser->scanner);

		struct ast_ast *right = getProduct(parser);
		left = token.type == token_Plus
			? ast_initSum(parser->arena, left, right)
			: ast_initDifference(parser->arena, left, right);
	}

	return left;
}

struct ast_ast *parser_getAst (parser_Parser parser, arena_Arena arena)
{
	parser->arena = arena;
	return getSum(parser);
}
