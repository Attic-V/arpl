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
