#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "emitter.h"
#include "irgen.h"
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
	irgen_Generator generator = irgen_createGenerator(parser);
	emitter_Emitter emitter = emitter_create(generator);

	emitter_setTarget(emitter, stdout);
	emitter_emit(emitter);

	emitter_destroy(emitter);
	return 0;
}

