#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arpl/file.h"

char *file_getContents (char *path)
{
	FILE *file = fopen(path, "r");
	if (file == NULL) {
		fprintf(stderr, "failed to open file: %s\n", strerror(errno));
		exit(1);
	}

	fseek(file, 0L, SEEK_END);
	size_t len = ftell(file);
	rewind(file);

	char *buf = malloc(len + 1);

	size_t transferred = fread(buf, sizeof(*buf), len, file);
	if (transferred < len) {
		fprintf(stderr, "failed to read file\n");
		exit(1);
	}

	buf[transferred] = '\0';

	fclose(file);
	return buf;
}
