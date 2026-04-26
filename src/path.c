#include <stdlib.h>
#include <string.h>

#include "rpl/path.h"
#include "rpl/posix.h"

char *path_getAbsolute(char *path)
{
	return realpath(path, NULL);
}

char *path_removeExtension(char *path)
{
	char *new = strdup(path);

	char *s = strrchr(new, '/');
	char *d = strrchr(new, '.');

	if (d != NULL && (s == NULL || d > s)) {
		*d = '\0';
	}

	return new;
}

bool path_hasSuffix(char *path, char *suffix)
{
	size_t pLen = strlen(path);
	size_t sLen = strlen(suffix);

	if (pLen < sLen) return false;
	return strcmp(path + pLen - sLen, suffix) == 0;
}
