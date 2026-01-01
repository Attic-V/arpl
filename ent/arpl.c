#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "parser.h"
#include "scanner.h"

int main (int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];

	FILE *stream = fopen(path, "r");
	scanner_Scanner scanner = scanner_create(stream);
	parser_Parser parser = parser_create(scanner);

	struct ast_ast *ast = parser_getAst(parser);

	if (!ast) {
		fprintf(stderr, "parsing failed\n");

		parser_destroy(parser);
		return EXIT_FAILURE;
	}

	ast_display(ast);
	ast_destroy(ast);

	parser_destroy(parser);
	return EXIT_SUCCESS;
}

