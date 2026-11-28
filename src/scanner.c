#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "scanner.h"

typedef struct {
	char *start;
	char *current;
	Token *tokens;
	int count;
	int line;
} Scanner;

static Scanner scanner;

static void addToken(TokenType type)
{
	scanner.tokens[scanner.count++] = (Token){
		.type = type,
		.lexeme = scanner.start,
		.length = scanner.current - scanner.start,
		.line = scanner.line,
	};
	scanner.tokens = realloc(
		scanner.tokens,
		sizeof(Token) * (scanner.count + 1)
	);
}

static bool check(char ch)
{
	return *scanner.current == ch;
}

static bool match(char ch)
{
	if (check(ch)) {
		scanner.current++;
		return true;
	}
	return false;
}

Token *scan (char *source)
{
	scanner.current = source;
	scanner.tokens = malloc(sizeof(Token));
	scanner.count = 0;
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

			case ',': addToken(     TT_Comma       ); continue;
			case '{': addToken(     TT_LBrace      ); continue;
			case '(': addToken(     TT_LParen      ); continue;
			case '}': addToken(     TT_RBrace      ); continue;
			case ')': addToken(     TT_RParen      ); continue;
			case ';': addToken(     TT_Semicolon   ); continue;

			case '&': addToken(     match('&') ? TT_And_And           : TT_And         ); continue;
			case '!': addToken(TT_Bang); continue;
			case '.': addToken(TT_Dot); continue;
			case '=': addToken(     match('=') ? TT_Equal_Equal       : TT_Equal       ); continue;
			case '*': addToken(TT_Star); continue;
			case '<': addToken(TT_Less); continue;
			case '+': addToken(TT_Plus); continue;
			case '-': addToken(TT_Minus); continue;

			case '|':
				if (match('|')) {
					addToken(TT_Pipe_Pipe);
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
			addToken(TT_Number);
			continue;
		}

		if (isalpha(ch)) {
			while (isalnum(*scanner.current)) {
				scanner.current++;
			}
			addToken(TT_Identifier);
			Token *token = &scanner.tokens[scanner.count - 1];
			char *buffer = malloc(token->length + 1);
			sprintf(buffer, "%.*s", token->length, token->lexeme);

			#define keyword(lexeme, tokentype) if (!strcmp(buffer, #lexeme)) { token->type = TT_##tokentype; continue; }
			keyword(bool, Bool)
			keyword(false, False)
			keyword(fn, Fn)
			keyword(if, If)
			keyword(return, Return)
			keyword(struct, Struct)
			keyword(true, True)
			keyword(u64, U64)
			keyword(var, Var)
			keyword(while, While)
			#undef keyword
			continue;
		}

		fprintf(stderr, "%d: error at '%c': unexpected character\n", scanner.line, ch);
	}

	addToken(TT_EOF);

	return scanner.tokens;
}
