#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/scanner.h"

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
	if (doesLexemeMatchLiteral("char")) return token_char;
	if (doesLexemeMatchLiteral("else")) return token_else;
	if (doesLexemeMatchLiteral("enum")) return token_enum;
	if (doesLexemeMatchLiteral("export")) return token_export;
	if (doesLexemeMatchLiteral("false")) return token_false;
	if (doesLexemeMatchLiteral("fn")) return token_fn;
	if (doesLexemeMatchLiteral("if")) return token_if;
	if (doesLexemeMatchLiteral("import")) return token_import;
	if (doesLexemeMatchLiteral("namespace")) return token_namespace;
	if (doesLexemeMatchLiteral("package")) return token_package;
	if (doesLexemeMatchLiteral("record")) return token_record;
	if (doesLexemeMatchLiteral("return")) return token_return;
	if (doesLexemeMatchLiteral("struct")) return token_struct;
	if (doesLexemeMatchLiteral("true")) return token_true;
	if (doesLexemeMatchLiteral("ulong")) return token_ulong;
	if (doesLexemeMatchLiteral("unit")) return token_unit;
	if (doesLexemeMatchLiteral("while")) return token_while;
	return token_identifier;
}

static void addToken (enum token_type type)
{
	if (count == capacity) {
		tokens = realloc(tokens, sizeof(*tokens) * (capacity *= 2));
	}

	tokens[count].type = type;
	tokens[count].lexeme = start;
	tokens[count].length = current - start;
	tokens[count].line = line;
	count++;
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

static bool peek (char ch)
{
	return *current != '\0' && current[1] == ch;
}

static void consumeCharacterValueOrEscapeSequence (void)
{
	if (!match('\\')) {
		switch (*current) {
		case '\n':
			fprintf(stderr,
				"%d: line breaks are not valid "
				"character values\n", line);
			current++;
			line++;
			break;
		case '\t':
			fprintf(stderr,
				"%d: tabs are not valid character literals\n",
				line);
			current++;
			break;
		default: current++;
		}
		return;
	}

	switch (*current) {
	case '0':
	case 'n': case 't':
	case '\\': case '\'': case '"':
		current++;
		break;
	case '\n':
		fprintf(stderr,
			"%d: line breaks are not allowed as escape sequences\n",
			line);
		current++;
		line++;
		break;
	case '\t':
		fprintf(stderr,
			"%d: tabs are not allowed as escape sequences\n", line);
		current++;
		break;
	default:
		fprintf(stderr, "%d: unknown escape sequence '\\%c'\n",
			line, *current++);
	}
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
			current++;
			addToken(token_eof);
			break;
		}

		switch (*current) {
		case '\n':
			line++;
			current++;
			continue;
		case '\r':
		case '\t':
		case ' ':
			current++;
			continue;

		case ',': current++; addToken(token_comma); continue;
		case '{': current++; addToken(token_lbrace); continue;
		case '(': current++; addToken(token_lparen); continue;
		case '}': current++; addToken(token_rbrace); continue;
		case ')': current++; addToken(token_rparen); continue;
		case ';': current++; addToken(token_semicolon); continue;
		case '*': current++; addToken(token_star); continue;
		case '+': current++; addToken(token_plus); continue;
		case '-': current++; addToken(token_minus); continue;
		case '!': current++; addToken(token_bang); continue;
		case '<': current++; addToken(token_less); continue;
		case '.': current++; addToken(token_dot); continue;
		case '>': current++; addToken(token_greater); continue;
		case '[': current++; addToken(token_lbracket); continue;
		case ']': current++; addToken(token_rbracket); continue;
		case '#': current++; addToken(token_hash); continue;
		case '@': current++; addToken(token_asperand); continue;

		case '=':
			current++;
			addToken(match('=') ? token_equalEqual : token_equal);
			continue;
		case '&':
			current++;
			addToken(match('&') ? token_andAnd : token_and);
			continue;
		case ':':
			current++;
			addToken(match(':') ? token_colonColon: token_colon);
			continue;
		}

		if (check('|') && peek('|')) {
			current += 2;
			addToken(token_pipePipe);
			continue;
		}

		if (isdigit(*current)) {
			while (isdigit(*current)) current++;
			addToken(token_number);
			continue;
		}

		if (isalpha(*current)) {
			while (isalpha(*current)) current++;
			addToken(getKeywordType());
			continue;
		}

		if (check('\'')) {
			int count = 0;

			current++;

			while (!match('\'')) {
				consumeCharacterValueOrEscapeSequence();
				count++;
			}
			if (count > 1) {
				fprintf(stderr,
					"%d: character literal contains "
					"more than one character value "
					"or escape sequence\n",
					line);
			}
			if (count == 0) {
				fprintf(stderr,
					"%d: character literal is empty\n",
					line);
			}

			addToken(token_character);
			continue;
		}

		if (check('"')) {
			current++;
			while (!match('"')) {
				consumeCharacterValueOrEscapeSequence();
			}
			addToken(token_string);
			continue;
		}

		fprintf(stderr, "%d: unexpected '%c'\n", line, *current++);
	}

	return tokens;
}
