#include "file.h"

#include <stdio.h>
#include <stdlib.h>

char *file_read (char *path)
{
	FILE *file = fopen(path, "r");

	fseek(file, 0, SEEK_END);
	long size = ftell(file);
	rewind(file);

	char *buf = malloc(size + 1);
	fread(buf, size, 1, file);
	buf[size] = '\0';

	fclose(file);
	return buf;
}
