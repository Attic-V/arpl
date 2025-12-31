#include "parser_internal.h"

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
