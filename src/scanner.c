#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arpl/scanner.h"

static char *start, *current;
static struct token_token *tokens;
static int count, capacity;
static int line;

static bool doesLexemeMatchLiteral (char *literal)
{
	size_t len = current - start;
	char *ptr = start;

	if (strlen(literal) != len) return false;
	return strncmp(literal, ptr, len) == 0;
}

static enum token_type getKeywordType (void)
{
	if (doesLexemeMatchLiteral("bool")) return token_bool;
	if (doesLexemeMatchLiteral("bool")) return token_bool;
	if (doesLexemeMatchLiteral("break")) return token_break;
	if (doesLexemeMatchLiteral("continue")) return token_continue;
	if (doesLexemeMatchLiteral("else")) return token_else;
	if (doesLexemeMatchLiteral("false")) return token_false;
	if (doesLexemeMatchLiteral("fn")) return token_fn;
	if (doesLexemeMatchLiteral("i16")) return token_i16;
	if (doesLexemeMatchLiteral("i32")) return token_i32;
	if (doesLexemeMatchLiteral("i64")) return token_i64;
	if (doesLexemeMatchLiteral("i8")) return token_i8;
	if (doesLexemeMatchLiteral("if")) return token_if;
	if (doesLexemeMatchLiteral("return")) return token_return;
	if (doesLexemeMatchLiteral("struct")) return token_struct;
	if (doesLexemeMatchLiteral("true")) return token_true;
	if (doesLexemeMatchLiteral("u16")) return token_u16;
	if (doesLexemeMatchLiteral("u32")) return token_u32;
	if (doesLexemeMatchLiteral("u64")) return token_u64;
	if (doesLexemeMatchLiteral("u8")) return token_u8;
	if (doesLexemeMatchLiteral("var")) return token_var;
	if (doesLexemeMatchLiteral("while")) return token_while;
	return token_identifier;
}

static void addToken (enum token_type type)
{
	if (count == capacity) {
		tokens = realloc(tokens, sizeof(*tokens) * (capacity *= 2));
	}

	tokens[count++] = (struct token_token){
		.type = type,
		.lexeme = start,
		.length = current - start,
		.line = line,
	};
}

static bool check (char ch)
{
	return *current == ch;
}

static bool match (char ch)
{
	if (check(ch)) {
		current++;
		return true;
	}
	return false;
}

struct token_token *scanner_scan (char *source)
{
	current = source;
	count = 0;
	capacity = 1;
	tokens = malloc(sizeof(*tokens) * capacity);
	line = 1;

	for (;;) {
		start = current;

		if (check('\0')) {
			addToken(token_eof);
			break;
		}

		char ch = *current++;
		switch (ch) {
		case '\n':
			line++;
		case '\r':
		case '\t':
		case ' ':
			continue;

		case '^': addToken(token_caret); continue;
		case ',': addToken(token_comma); continue;
		case '{': addToken(token_lbrace); continue;
		case '[': addToken(token_lbracket); continue;
		case '(': addToken(token_lparen); continue;
		case '}': addToken(token_rbrace); continue;
		case ']': addToken(token_rbracket); continue;
		case ')': addToken(token_rparen); continue;
		case ';': addToken(token_semicolon); continue;
		case '~': addToken(token_tilde); continue;

		case '&':
			addToken(match('&') ? token_andAnd : token_and);
			continue;
		case '!':
			addToken(match('=') ? token_bangEqual : token_bang);
			continue;
		case '.':
			addToken(match('.') ? token_dotDot : token_dot);
			continue;
		case '=':
			addToken(match('=') ? token_equalEqual : token_equal);
			continue;
		case '|':
			addToken(match('|') ? token_pipePipe : token_pipe);
			continue;
		case '*':
			addToken(match('=') ? token_starEqual : token_star);
			continue;
		case '+':
			addToken(match('=') ? token_plusEqual : token_plus);
			continue;
		case '-':
			addToken(
				match('>') ? token_minusGreater :
				match('=') ? token_minusEqual :
				token_minus
			);
			continue;
		}

		if (isdigit(ch)) {
			while (isdigit(*current)) {
				current++;
			}
			addToken(token_number);
			continue;
		}

		if (isalpha(ch)) {
			while (isalnum(*current)) current++;
			addToken(getKeywordType());
			continue;
		}

		fprintf(stderr,
			"%d: error at '%c': unexpected character\n", line, ch);
	}

	return tokens;
}
