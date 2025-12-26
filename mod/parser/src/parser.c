#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "cst.h"
#include "token.h"

struct parser_parser *parser_create (void)
{
	struct parser_parser *parser = malloc(sizeof(struct parser_parser));
	parser->scanner = NULL;
	return parser;
}

void parser_destroy (struct parser_parser *parser)
{
	free(parser);
}

void parser_attach (struct parser_parser *parser, struct scanner_scanner *scanner)
{
	parser->scanner = scanner;
}

void parser_detach (struct parser_parser *parser)
{
	parser->scanner = NULL;
}

static struct cst_cst *getNumberLiteral (struct parser_parser *parser)
{
	struct token_token *token = scanner_getToken(parser->scanner);

	if (!token_isNumber(token)) {
		return cst_createUnexpectedToken(token);
	}

	return cst_createNumberLiteral(token);
}

struct cst_cst *parser_getCst (struct parser_parser *parser)
{
	return getNumberLiteral(parser);
}
