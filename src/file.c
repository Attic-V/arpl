#include <stdio.h>
#include <stdlib.h>

#include "file.h"

char *read_file(char *path)
{
	FILE *fp = fopen(path, "r");
	if (fp == NULL) {
		fprintf(stderr, "could not open file\n");
		exit(1);
	}

	fseek(fp, 0, SEEK_END);
	size_t size = ftell(fp);
	rewind(fp);

	char *buf = malloc(size + 1);

	size_t size_read = fread(buf, sizeof(char), size, fp);
	if (size_read < size) {
		fprintf(stderr, "could not read file\n");
		fclose(fp);
		exit(1);
	}

	buf[size_read] = '\0';

	fclose(fp);
	return buf;
}
