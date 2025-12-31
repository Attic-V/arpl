#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "parser.h"
#include "scanner.h"

static void teardown (parser_Parser parser, scanner_Scanner scanner)
{
	parser_detach(parser);

	scanner_destroy(scanner);
	parser_destroy(parser);
}

int main (int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];

	FILE *stream = fopen(path, "r");
	struct scanner_scanner *scanner = scanner_create(stream);
	struct parser_parser *parser = parser_create();

	parser_attach(parser, scanner);

	struct ast_ast *ast = parser_getAst(parser);

	if (!ast) {
		fprintf(stderr, "parsing failed\n");

		teardown(parser, scanner);
		return EXIT_FAILURE;
	}

	ast_display(ast);
	ast_destroy(ast);

	teardown(parser, scanner);
	return EXIT_SUCCESS;
}

