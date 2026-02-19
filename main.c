#include <stdio.h>
#include <stdlib.h>

int main (int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];
	FILE *file = fopen(path, "r");

	fseek(file, 0, SEEK_END);
	long size = ftell(file);
	rewind(file);

	char *buf = malloc(size + 1);
	fread(buf, size, 1, file);
	buf[size] = '\0';

	fclose(file);

	int value = atoi(buf);
	printf("int main (void) { return %d; }\n", value);

	free(buf);

	return 0;
}
