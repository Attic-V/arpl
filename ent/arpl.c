#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "file.h"
#include "parser.h"
#include "scanner.h"

static void teardown (
	struct parser_parser *parser,
	struct scanner_scanner *scanner,
	FILE *stream
)
{
	scanner_detach(scanner);
	parser_detach(parser);

	fclose(stream);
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

	struct scanner_scanner *scanner = scanner_create();
	struct parser_parser *parser = parser_create();

	scanner_attach(scanner, stream);
	parser_attach(parser, scanner);

	struct ast_ast *ast = parser_getAst(parser);

	if (!ast) {
		fprintf(stderr, "parsing failed\n");

		teardown(parser, scanner, stream);
		return EXIT_FAILURE;
	}

	ast_display(ast);
	ast_destroy(ast);

	teardown(parser, scanner, stream);
	return EXIT_SUCCESS;
}

