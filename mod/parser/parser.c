#include "parser.h"
#include "parser_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "token.h"

parser_Parser parser_create (scanner_Scanner scanner)
{
	struct parser_parser *parser = malloc(sizeof(struct parser_parser));
	parser->scanner = scanner;
	parser->ast = NULL;
	return parser;
}

void parser_destroy (struct parser_parser *parser)
{
	ast_destroy(parser->ast);
	scanner_destroy(parser->scanner);
	free(parser);
}

static ast_Ast getNumber (parser_Parser parser)
{
	struct token_token token = scanner_getToken(parser->scanner);

	if (token.type == token_Number) {
		char *buf = malloc(token.length + 1);
		sprintf(buf, "%.*s", token.length, token.lexeme);
		int value = atoi(buf);
		free(buf);
		return ast_createNumber(value);
	}

	fprintf(stderr, "unexpected '%.*s'\n", token.length, token.lexeme);
	return NULL;
}

static ast_Ast getSum (parser_Parser parser)
{
	ast_Ast left = getNumber(parser);

	for (
		struct token_token token = scanner_peekToken(parser->scanner);
		token.type == token_Plus;
		token = scanner_peekToken(parser->scanner)
	) {
		scanner_getToken(parser->scanner);
		ast_Ast right = getNumber(parser);
		if (!right) return left;
		left = ast_createSum(left, right);
	}

	return left;
}

ast_Ast parser_getAst (parser_Parser parser)
{
	if (!parser->ast) {
		parser->ast = getSum(parser);
	}

	return ast_copy(parser->ast);
}
