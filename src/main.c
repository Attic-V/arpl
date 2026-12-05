#include <stdio.h>

#include "file.h"
#include "ir.h"
#include "ir_debug.h"
#include "parser.h"
#include "scanner.h"
#include "token.h"

int main(int argc, char **argv)
{
	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];
	char *source = read_file(path);

	init_scanner(source);
	init_parser();

	struct ir ir = parse();
	debug_ir(ir);

	return 0;
}
