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
	char *new = strcpy(malloc(strlen(path)), path);
	char *end = new;

	for (end = new + strlen(new); end > new; end--) {
		if (*end == '/') break;

		if (*end == '.') {
			*end = '\0';
			break;
		}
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
