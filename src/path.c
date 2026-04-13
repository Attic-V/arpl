#include <stdlib.h>
#include <string.h>

#include "rpl/path.h"
#include "rpl/posix_compat.h"

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

bool path_hasSuffix(char *path, char *suffix)
{
	char *pi = path + strlen(path) - 1;
	char *si = suffix + strlen(suffix) - 1;

	for (;;) {
		char *p_start, *s_start;

		char *p_end = pi;
		char *s_end = si;

		while (pi >= path && *pi != '/') pi--;
		p_start = pi + 1;

		while (si >= suffix && *si != '/') si--;
		s_start = si + 1;

		if ((p_end - p_start) != (s_end - s_start)) return false;
		if (strncmp(p_start, s_start, p_end - p_start + 1)) {
			return false;
		}
		if (si < suffix) return true;

		pi--;
		si--;

		if (pi < path) return false;
	}
}

char *path_canonicalDir(char *path)
{
	char *tmp = malloc(strlen(path) + 1);
	char *resolved = malloc(PATH_MAX);

	strcpy(tmp, path);
	realpath(dirname(tmp), resolved);

	free(tmp);
	return resolved;
}
