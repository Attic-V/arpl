#include <stdio.h>
#include <stdlib.h>

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/file.h"
#include "rpl/intermediate/l1.h"
#include "rpl/parser.h"
#include "rpl/pass.h"
#include "rpl/scanner.h"
#include "rpl/token.h"

int main (int argc, char **argv)
{
	char *path;

	Arena astArena;
	Arena l1Arena;

	char *source;
	struct token_token *tokens;
	struct ast_ast *ast;
	struct l1_root *l1;

	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	path = argv[1];

	astArena = arena_create();
	l1Arena = arena_create();

	source = file_getContents(path);
	tokens = scanner_scan(source);
	ast = parser_parse(tokens, astArena);
	free(source);
	free(tokens);

	ast_display(ast);
	l1 = pass_resolveModules(ast, l1Arena, path);
	arena_destroy(astArena);
	printf("================================\n");

	l1_display(l1);
	arena_destroy(l1Arena);

	return 0;
}
