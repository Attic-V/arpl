#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <arena/arena.h>

#include "rpl/ast.h"
#include "rpl/file.h"
#include "rpl/parser.h"
#include "rpl/pass.h"
#include "rpl/scanner.h"
#include "rpl/symbol_table.h"
#include "rpl/token.h"

struct cliArgs {
	char *path;

	char **includev;
	int includec;
};

static struct cliArgs parseCliArgs(int argc, char **argv)
{
	int i;
	int capacity = 1;

	struct cliArgs args;
	args.path = NULL;
	args.includev = malloc(sizeof(*args.includev) * capacity);
	args.includec = 0;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-I") == 0) {
			if (args.includec == capacity) {
				args.includev = realloc(
					args.includev,
					sizeof(*args.includev) * (capacity *= 2)
				);
			}
			args.includev[args.includec++] = argv[++i];
			continue;
		}

		args.path = argv[i];
	}

	return args;
}

int main (int argc, char **argv)
{
	struct cliArgs args;

	Arena astArena;
	Arena symbolArena;

	char *source;
	struct token_token *tokens;
	struct ast_ast *ast;

	SymbolTable symbolTable;

	if (argc == 1) {
		fprintf(stderr, "usage: %s <path> [-I <path>]*\n", argv[0]);
		return 1;
	}

	args = parseCliArgs(argc, argv);
	if (args.path == NULL) {
		fprintf(stderr, "missing path argument\n");
		return 1;
	}

	astArena = arena_create();
	symbolArena = arena_create();

	source = file_getContents(args.path);
	tokens = scanner_scan(source);
	ast = parser_parse(tokens, astArena);
	free(source);
	free(tokens);

	ast_display(ast);
	pass_verifyFileLocation(ast, args.path);
	symbolTable = pass_buildSymbolTable(ast, symbolArena);
	arena_destroy(astArena);
	printf("================================\n");

	symbolTable_display(symbolTable);
	symbolTable_destroy(symbolTable);
	arena_destroy(symbolArena);

	free(args.includev);

	return 0;
}
