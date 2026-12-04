#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "scanner.h"

static char *cur;

static bool is_id_char(char c)
{
	return islower(c) || c == '_';
}

void set_scanner_source(char *source)
{
	cur = source;
}

struct token make_token(char *start, char *end, enum token_type type)
{
	struct token token = {
		.type = type,
		.lexeme = start,
		.len = end - start,
	};

	// save token to debug file here
	printf(
		"%s '%.*s'\n",
		get_token_type_str(token.type),
		token.len,
		token.lexeme
	);

	return token;
}

struct token get_token(void)
{
	while (isspace(*cur)) {
		cur++;
	}

	char *start = cur;

	if (*cur == '\0') {
		cur++;
		return make_token(start, cur, token_eof);
	}

	if (is_id_char(*cur)) {
		while (is_id_char(*cur)) {
			cur++;
		}
		return make_token(start, cur, token_identifier);
	}

	fprintf(stderr, "unexpected character '%c'\n", *cur);
	exit(1);
}
