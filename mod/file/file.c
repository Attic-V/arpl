#include <stdio.h>
#include <stdlib.h>

char *file_read (char *path)
{
	FILE *stream = fopen(path, "r");
	if (stream == NULL) {
		perror("failed to open file");
		return NULL;
	}

	fseek(stream, 0, SEEK_END);
	long size = ftell(stream);
	rewind(stream);

	char *buf = malloc(size + 1);
	fread(buf, 1, size, stream);
	buf[size] = '\0';

	fclose(stream);

	return buf;
}
