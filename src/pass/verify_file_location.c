#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/pass.h"
#include "rpl/path.h"

static char *getPathSuffix(struct ast_namespace *namespace)
{
	int i;

	char *suffix = malloc(1);
	suffix[0] = '\0';

	for (i = 0; i < namespace->segmentc; i++) {
		suffix = realloc(
			suffix,
			strlen(suffix) + 1 + strlen(namespace->segmentv[i]) + 1
		);

		strcat(suffix, namespace->segmentv[i]);

		if (i < namespace->segmentc - 1) {
			strcat(suffix, "/");
		}
	}

	return suffix;
}

void pass_verifyFileLocation(struct ast_ast *ast, char *path)
{
	char *absolute = path_getAbsolute(path);
	char *trimmed = path_removeExtension(absolute);
	char *suffix = getPathSuffix(ast->namespace);

	if (!path_hasSuffix(trimmed, suffix)) {
		fprintf(stderr,
			"directory structure does not conform to namespace\n");
	}

	free(absolute);
	free(trimmed);
	free(suffix);
}
