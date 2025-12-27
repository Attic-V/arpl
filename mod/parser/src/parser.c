#include "internal.h"

#include <stdlib.h>

#include "ast.h"
#include "cst.h"

struct parser_parser *parser_create (void)
{
	struct parser_parser *parser = malloc(sizeof(struct parser_parser));
	parser->scanner = NULL;
	parser->ast = NULL;
	parser->cst = NULL;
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
	parser->cst = NULL;
}

void parser_detach (struct parser_parser *parser)
{
	parser->scanner = NULL;
	ast_destroy(parser->ast);
	cst_destroy(parser->cst);
}
