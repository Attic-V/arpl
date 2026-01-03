#include "scanner.h"
#include "scanner_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "file.h"

scanner_Scanner scanner_create (char *path)
{
	scanner_Scanner scanner = malloc(sizeof(*scanner));

	scanner->source = file_read(path);
	scanner->current = scanner->source;
	scanner->hasNext = false;
	scanner->row = 1;
	scanner->col = 1;

	return scanner;
}

void scanner_destroy (scanner_Scanner scanner)
{
	free(scanner->source);
	free(scanner);
}

static bool isDigit (char c)
{
	return '0' <= c && c <= '9';
}

static char getChar (scanner_Scanner scanner)
{
	char c = *scanner->current++;
	scanner->col++;
	if (c == '\n') {
		scanner->row++;
		scanner->col = 1;
	}
	return c;
}

static char peekChar (scanner_Scanner scanner)
{
	return *scanner->current;
}

static void unexpect (int row, int col, char c)
{
	fprintf(stderr, "%d:%d: unexpected '%c'\n", row, col, c);
}

static void setNext (scanner_Scanner scanner, enum token_type type)
{
	size_t length = scanner->current - scanner->start;

	scanner->next = (struct token_token){
		.type = type,
		.lexeme = scanner->start,
		.length = length,
		.row = scanner->row,
		.col = scanner->col - length,
	};
	scanner->hasNext = true;
}

static void queueToken (scanner_Scanner scanner)
{
	if (scanner->hasNext) return;
	if (!scanner->source) return;

	scanner->start = scanner->current;

	char c = getChar(scanner);
	switch (c) {
	case '\n':
	case ' ':
		queueToken(scanner);
		return;
	case '\0':
		setNext(scanner, token_Eof);
		return;
	case '+':
		setNext(scanner, token_Plus);
		return;
	case '-':
		setNext(scanner, token_Minus);
		return;
	case '*':
		setNext(scanner, token_Star);
		return;
	case '(':
		setNext(scanner, token_LParen);
		return;
	case ')':
		setNext(scanner, token_RParen);
		return;
	case ';':
		setNext(scanner, token_Semicolon);
		return;
	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
		while (isDigit(peekChar(scanner))) {
			getChar(scanner);
		}
		setNext(scanner, token_Number);
		return;
	}

	unexpect(scanner->row, scanner->col - 1, c);
	queueToken(scanner);
}

struct token_token scanner_getToken (scanner_Scanner scanner)
{
	queueToken(scanner);

	scanner->hasNext = false;
	return scanner->next;
}

struct token_token scanner_peekToken (scanner_Scanner scanner)
{
	queueToken(scanner);

	return scanner->next;
}

void scanner_expectToken (scanner_Scanner scanner, enum token_type type)
{
	if (scanner_consumeToken(scanner, type)) return;

	struct token_token token = scanner_peekToken(scanner);

	if (token.type == token_Eof) {
		fprintf(stderr, "EOF: expected %s\n", token_getTypeLabel(type));
		return;
	}

	fprintf(stderr, "%d:%d: expected %s, encountered '%.*s'\n",
		token.row, token.col,
		token_getTypeLabel(type),
		token.length, token.lexeme
	);
}

bool scanner_consumeToken (scanner_Scanner scanner, enum token_type type)
{
	if (scanner_peekToken(scanner).type == type) {
		scanner_getToken(scanner);
		return true;
	}

	return false;
}
