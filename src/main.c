#include <stdio.h>
#include <stdlib.h>

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/file.h"
#include "rpl/parser.h"
#include "rpl/scanner.h"
#include "rpl/token.h"

int main (int argc, char **argv)
{
	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];

	Arena astArena = arena_create();

	char *source = file_getContents(path);
	struct token_token *tokens = scanner_scan(source);
	struct ast_ast *ast = parser_parse(tokens, astArena);

	ast_display(ast);

	free(source);
	free(tokens);
	arena_destroy(astArena);

	return 0;
}
