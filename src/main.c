#include <stdio.h>

#include "file.h"
#include "ir.h"
#include "parser.h"
#include "scanner.h"
#include "symbol_table.h"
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

	st_init();
	init_parser();
	parse();

	return 0;
}
