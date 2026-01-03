#include <stdio.h>
#include <stdlib.h>

#include "emitter.h"
#include "generator.h"
#include "parser.h"
#include "scanner.h"

int main (int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];

	scanner_Scanner scanner = scanner_create(path);
	parser_Parser parser = parser_create(scanner);
	generator_Generator generator = generator_create(parser);
	emitter_Emitter emitter = emitter_create(generator);

	emitter_setTarget(emitter, stdout);
	emitter_emit(emitter);

	emitter_destroy(emitter);
	return 0;
}

