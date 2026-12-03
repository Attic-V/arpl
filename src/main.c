#include <stdio.h>

#include "file.h"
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

	set_scanner_source(source);
	struct token token = get_token();

	print_token(token);

	return 0;
}
