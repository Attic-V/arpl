#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "scanner.h"

static char *cur;
static char *debug_path = "debug.tokens";
static FILE *debug_fp;

static bool is_id_char(char c)
{
	return islower(c) || c == '_';
}

static bool does_lex_equ(char *start, char *end, char *s)
{
	size_t len = end - start;
	return len == strlen(s) && strncmp(start, s, len) == 0;
}

void init_scanner(char *source)
{
	cur = source;

	remove(debug_path);
	debug_fp = fopen(debug_path, "a");
}

struct token make_token(char *start, char *end, enum token_type type)
{
	struct token token = {
		.type = type,
		.lexeme = start,
		.len = end - start,
	};

	fprintf(
		debug_fp, "%-15s '%.*s'\n",
		get_token_type_str(token.type),
		token.len, token.lexeme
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
		fclose(debug_fp);
		return make_token(start, cur, token_eof);
	}

	switch (*cur) {
	case '(':
		cur++;
		return make_token(start, cur, token_lparen);
	case ')':
		cur++;
		return make_token(start, cur, token_rparen);
	case '{':
		cur++;
		return make_token(start, cur, token_lbrace);
	case '}':
		cur++;
		return make_token(start, cur, token_rbrace);
	}

	if (is_id_char(*cur)) {
		while (is_id_char(*cur)) {
			cur++;
		}

		enum token_type type = token_identifier;

		if (does_lex_equ(start, cur, "fn")) type = token_fn;
		if (does_lex_equ(start, cur, "return")) type = token_return;
		if (does_lex_equ(start, cur, "ulong")) type = token_ulong;

		return make_token(start, cur, type);
	}

	fprintf(stderr, "unexpected character '%c'\n", *cur);
	exit(1);
}
