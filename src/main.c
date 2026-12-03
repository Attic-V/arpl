#include <stdio.h>

#include "file.h"

int main(int argc, char **argv)
{
	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];
	char *source = read_file(path);
	(void)source;

	return 0;
}
