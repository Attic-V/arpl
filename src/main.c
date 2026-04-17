#include <stdio.h>
#include <stdlib.h>

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/file.h"
#include "rpl/parser.h"
#include "rpl/pass.h"
#include "rpl/scanner.h"
#include "rpl/token.h"

int main (int argc, char **argv)
{
	char *path;

	Arena astArena;

	char *source;
	struct token_token *tokens;
	struct ast_ast *ast;

	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	path = argv[1];

	astArena = arena_create();

	source = file_getContents(path);
	tokens = scanner_scan(source);
	ast = parser_parse(tokens, astArena);
	free(source);
	free(tokens);

	ast_display(ast);
	pass_verifyFileLocation(ast, path);
	arena_destroy(astArena);

	return 0;
}
