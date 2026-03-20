#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arpl/memory.h"
#include "arpl/scanner.h"

typedef struct {
	char *start;
	char *current;
	struct token_token *tokens;
	int count, capacity;
	int line;
} Scanner;

static Scanner scanner;

static void addToken (enum token_type type);
static bool check (char ch);
static bool match (char ch);

struct token_token *scan (char *source)
{
	scanner.current = source;
	scanner.count = 0;
	scanner.capacity = 1;
	scanner.tokens = malloc(sizeof(struct token_token) * scanner.capacity);
	scanner.line = 1;

	for (;;) {
		if (check('\0')) break;

		scanner.start = scanner.current;

		char ch = *scanner.current++;
		switch (ch) {
			case '\n':
				scanner.line++;
			case '\r':
			case '\t':
			case ' ':
				continue;

			case '^': addToken(     token_caret       ); continue;
			case ':': addToken(     token_colon       ); continue;
			case ',': addToken(     token_comma       ); continue;
			case '{': addToken(     token_lbrace      ); continue;
			case '[': addToken(     token_lbracket    ); continue;
			case '(': addToken(     token_lparen      ); continue;
			case '?': addToken(     token_question    ); continue;
			case '}': addToken(     token_rbrace      ); continue;
			case ']': addToken(     token_rbracket    ); continue;
			case ')': addToken(     token_rparen      ); continue;
			case ';': addToken(     token_semicolon   ); continue;
			case '~': addToken(     token_tilde       ); continue;

			case '&': addToken(     match('&') ? token_andAnd           : token_and         ); continue;
			case '!': addToken(     match('=') ? token_bangEqual        : token_bang        ); continue;
			case '.': addToken(     match('.') ? token_dotDot           : token_dot         ); continue;
			case '=': addToken(     match('=') ? token_equalEqual       : token_equal       ); continue;
			case '|': addToken(     match('|') ? token_pipePipe         : token_pipe        ); continue;
			case '*': addToken(     match('=') ? token_starEqual        : token_star        ); continue;

			case '<': addToken(     match('<') ? token_lessLess         : match('=') ? token_lessEqual        : token_less        ); continue;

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

			case '>':
				if (check('>')) {
					scanner.current++;
					addToken(token_greaterGreater);
					continue;
				}
				break;
			case '/':
				if (match('/')) {
					while (!check('\0') && !match('\n')) {
						scanner.current++;
					}
					scanner.line++;
					continue;
				}
				if (match('*')) {
					while (!check('\0') && !(match('*') && match('/'))) {
						if (match('\n')) scanner.line++;
						else scanner.current++;
					}
					if (check('\0')) {
						fprintf(stderr, "%d: error at EOF: unclosed comment\n", scanner.line);
					}
					continue;
				}
		}

		if (isdigit(ch)) {
			while (isdigit(*scanner.current)) {
				scanner.current++;
			}
			addToken(token_number);
			continue;
		}

		if (isalpha(ch)) {
			while (isalnum(*scanner.current)) {
				scanner.current++;
			}
			addToken(token_identifier);
			struct token_token *token = &scanner.tokens[scanner.count - 1];
			char *buffer = mem_alloc(token->length + 1);
			sprintf(buffer, "%.*s", token->length, token->lexeme);

			#define keyword(lexeme, tokentype) if (!strcmp(buffer, #lexeme)) { token->type = token_##tokentype; continue; }
			keyword(bool, bool)
			keyword(break, break)
			keyword(continue, continue)
			keyword(else, else)
			keyword(false, false)
			keyword(fn, fn)
			keyword(i16, i16)
			keyword(i32, i32)
			keyword(i64, i64)
			keyword(i8, i8)
			keyword(if, if)
			keyword(return, return)
			keyword(struct, struct)
			keyword(true, true)
			keyword(u16, u16)
			keyword(u32, u32)
			keyword(u64, u64)
			keyword(u8, u8)
			keyword(var, var)
			keyword(while, while)
			#undef keyword
			continue;
		}

		fprintf(stderr, "%d: error at '%c': unexpected character\n", scanner.line, ch);
	}

	addToken(token_eof);

	struct token_token *t = mem_alloc(sizeof(struct token_token) * scanner.count);
	memcpy(t, scanner.tokens, sizeof(struct token_token) * scanner.count);
	free(scanner.tokens);

	return t;
}

static void addToken (enum token_type type)
{
	if (scanner.count == scanner.capacity) {
		scanner.tokens = realloc(
			scanner.tokens,
			sizeof(struct token_token) * (scanner.capacity *= 2)
		);
	}

	scanner.tokens[scanner.count++] = (struct token_token){
		.type = type,
		.lexeme = scanner.start,
		.length = scanner.current - scanner.start,
		.line = scanner.line,
	};
}

static bool check (char ch)
{
	return *scanner.current == ch;
}

static bool match (char ch)
{
	if (check(ch)) {
		scanner.current++;
		return true;
	}
	return false;
}
