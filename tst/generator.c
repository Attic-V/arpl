#include "generator.h"
#include "instruction.h"
#include "parser.h"
#include "scanner.h"

int main (int argc, char **argv)
{
	(void)argc;
	char *path = argv[1];

	scanner_Scanner scanner = scanner_create(path);
	parser_Parser parser = parser_create(scanner);
	generator_Generator generator = generator_create(parser);

	for (;;) {
		struct instruction_instruction instruction =
			generator_getInstruction(generator);
		instruction_display(instruction);
		if (instruction.type == instruction_End) break;
	}

	generator_destroy(generator);
	return 0;
}
