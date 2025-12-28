#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "cst.h"
#include "emitter.h"
#include "file.h"
#include "hir.h"
#include "irgen.h"
#include "mir.h"
#include "parser.h"
#include "semantic.h"
#include "scanner.h"

static void teardown (
	struct parser_parser *parser,
	struct scanner_scanner *scanner,
	struct file_reader *reader
)
{
	scanner_detach(scanner);
	parser_detach(parser);

	file_close(reader);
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

	struct file_reader *reader = file_open(path);
	struct scanner_scanner *scanner = scanner_create();
	struct parser_parser *parser = parser_create();

	scanner_attach(scanner, reader);
	parser_attach(parser, scanner);

	struct ast_ast *ast = parser_getAst(parser);

	if (!ast) {
		fprintf(stderr, "parsing failed\n");

		teardown(parser, scanner, reader);
		return EXIT_FAILURE;
	}

	semantic_analyze(ast);
	ast_destroy(ast);

	struct irgen_gen *gen = irgen_create();
	struct emitter_emitter *cEmitter = emitter_createCEmitter();

	irgen_attach(gen, parser);
	emitter_attach(cEmitter, gen);

	emitter_target(cEmitter, stdout);
	emitter_emit(cEmitter);

	irgen_detach(gen);
	emitter_detach(cEmitter);

	irgen_destroy(gen);
	emitter_destroy(cEmitter);
	teardown(parser, scanner, reader);
	return EXIT_SUCCESS;
}

