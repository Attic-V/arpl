#include <stdio.h>
#include <stdlib.h>

#include "file.h"

int main (int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];
	char *source = file_read(path);

	int value = atoi(source);
	printf("int main (void) { return %d; }\n", value);

	free(source);

	return 0;
}
