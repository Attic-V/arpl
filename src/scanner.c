#include <stdio.h>
#include <stdlib.h>

#include "scanner.h"

static char *cur;

void set_scanner_source(char *source)
{
	cur = source;
}

struct token make_token(char *start, char *end, enum token_type type)
{
	(void)start;
	(void)end;

	return (struct token){
		.type = type,
	};
}

struct token get_token(void)
{
	char *start = cur;

	if (*cur == '\0') {
		cur++;
		return make_token(start, cur, token_eof);
	}

	fprintf(stderr, "unexpected character '%c'\n", *cur);
	exit(1);
}
