#include "parser.h"
#include "parser_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"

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
	token_Token token = scanner_getToken(parser->scanner);

	if (token_isNumber(token)) {
		int value = token_getNumberValue(token);
		token_destroy(token);
		return ast_createNumber(value);
	}

	char *format = token_format(token);
	fprintf(stderr, "Unexpected token: %s\n", format);
	free(format);
	token_destroy(token);
	return NULL;
}

static ast_Ast getSum (parser_Parser parser)
{
	ast_Ast left = getNumber(parser);

	token_Token token;
	for (
		token = scanner_peekToken(parser->scanner);
		token_isPlus(token);
		token = scanner_peekToken(parser->scanner)
	) {
		token_destroy(token);

		scanner_consumeToken(parser->scanner);
		ast_Ast right = getNumber(parser);
		left = ast_createSum(left, right);
	}
	token_destroy(token);

	return left;
}

ast_Ast parser_getAst (parser_Parser parser)
{
	if (!parser->ast) {
		parser->ast = getSum(parser);
	}

	return ast_copy(parser->ast);
}
