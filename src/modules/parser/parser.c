#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "cst.h"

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

struct cst_cst *parser_getCst (struct parser_parser *parser)
{
	struct token_token token = scanner_getToken(parser->scanner);
	switch (token.type) {
	case token_type_eof:
		return cst_createEmpty();
		break;
	case token_type_newline:
		return cst_createNewline();
		break;
	case token_type_number:
		return cst_createNumber(token.as.number.value);
		break;
	case token_type_unexpected:
		return cst_createUnexpected(token.as.unexpected.c);
		break;
	}
	abort();
}

