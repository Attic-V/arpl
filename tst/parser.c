#include "ast.h"
#include "parser.h"
#include "scanner.h"

int main (int argc, char **argv)
{
	(void)argc;

	char *path = argv[1];
	scanner_Scanner scanner = scanner_create(path);
	parser_Parser parser = parser_create(scanner);

	arena_Arena arena = arena_create();
	struct ast_ast *ast = parser_getAst(parser, arena);
	ast_display(ast);
	arena_destroy(arena);

	parser_destroy(parser);
	return 0;
}
