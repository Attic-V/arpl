#include "parser.h"
#include "parser_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"

struct parser_parser *parser_create (void)
{
	struct parser_parser *parser = malloc(sizeof(struct parser_parser));
	parser->scanner = NULL;
	parser->ast = NULL;
	return parser;
}

void parser_destroy (struct parser_parser *parser)
{
	free(parser);
}

void parser_attach (struct parser_parser *parser, struct scanner_scanner *scanner)
{
	parser->scanner = scanner;
	parser->ast = NULL;
}

void parser_detach (struct parser_parser *parser)
{
	parser->scanner = NULL;
	ast_destroy(parser->ast);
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

ast_Ast parser_getAst (parser_Parser parser)
{
	if (!parser->ast) {
		parser->ast = getNumber(parser);
	}

	return ast_copy(parser->ast);
}
