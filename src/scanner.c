#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "scanner.h"

static char *start;
static char *cur;
static int line;

static char *debug_path = "debug.tokens";
static FILE *debug_fp;

static bool is_id_char(char c)
{
	return islower(c) || c == '_';
}

static bool does_lex_equ(char *s)
{
	size_t len = cur - start;
	return len == strlen(s) && strncmp(start, s, len) == 0;
}

void init_scanner(char *source)
{
	cur = source;
	line = 1;

	remove(debug_path);
	debug_fp = fopen(debug_path, "a");
}

struct token make_token(enum token_type type)
{
	struct token token = new_token(type, start, cur - start, line);

	fprintf(
		debug_fp, "%7d %-15s '%.*s'\n",
		token.line,
		get_token_type_str(token.type),
		token.len, token.lexeme
	);

	return token;
}

struct token get_token(void)
{
	while (isspace(*cur)) {
		if (*cur == '\n') line++;
		cur++;
	}

	start = cur;

	if (*cur == '\0') {
		cur++;
		struct token t = make_token(token_eof);
		fclose(debug_fp);
		return t;
	}

	switch (*cur) {
	case '(':
		cur++;
		return make_token(token_lparen);
	case ')':
		cur++;
		return make_token(token_rparen);
	case '{':
		cur++;
		return make_token(token_lbrace);
	case '}':
		cur++;
		return make_token(token_rbrace);
	case ';':
		cur++;
		return make_token(token_semicolon);
	case '+':
		cur++;
		return make_token(token_plus);
	case '*':
		cur++;
		return make_token(token_star);
	case ',':
		cur++;
		return make_token(token_comma);
	}

	if (*cur == '|' && cur[1] == '|') {
		cur += 2;
		return make_token(token_pipe_pipe);
	}

	if (*cur == '&' && cur[1] == '&') {
		cur += 2;
		return make_token(token_and_and);
	}

	if (is_id_char(*cur)) {
		while (is_id_char(*cur)) {
			cur++;
		}

		enum token_type type = token_identifier;

		if (does_lex_equ("fn")) type = token_fn;
		if (does_lex_equ("return")) type = token_return;
		if (does_lex_equ("ulong")) type = token_ulong;
		if (does_lex_equ("true")) type = token_true;
		if (does_lex_equ("false")) type = token_false;
		if (does_lex_equ("while")) type = token_while;
		if (does_lex_equ("if")) type = token_if;
		if (does_lex_equ("else")) type = token_else;
		if (does_lex_equ("var")) type = token_var;

		return make_token(type);
	}

	if (isdigit(*cur)) {
		while (isdigit(*cur)) {
			cur++;
		}

		if (start[0] == '0' && cur - start > 1) {
			fprintf(
				stderr,
				"%d: numbers starting with '0' must be zero\n",
				line
			);
			exit(1);
		}

		return make_token(token_number);
	}

	fprintf(stderr, "%d: unexpected character '%c'\n", line, *cur);
	exit(1);
}
