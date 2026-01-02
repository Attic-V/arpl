#include "scanner.h"
#include "scanner_internal.h"

#include <stdio.h>
#include <stdlib.h>

scanner_Scanner scanner_create (char *path)
{
	scanner_Scanner scanner = malloc(sizeof(*scanner));

	FILE *stream = fopen(path, "r");

	fseek(stream, 0, SEEK_END);
	long size = ftell(stream);
	rewind(stream);

	scanner->source = malloc(size + 1);
	fread(scanner->source, 1, size, stream);
	scanner->source[size] = '\0';

	fclose(stream);

	scanner->current = scanner->source;
	scanner->hasNext = false;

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

static void setNext (scanner_Scanner scanner, enum token_type type)
{
	scanner->next = (struct token_token){
		.type = type,
		.lexeme = scanner->start,
		.length = scanner->current - scanner->start,
	};
	scanner->hasNext = true;
}

static void queueToken (scanner_Scanner scanner)
{
	if (scanner->hasNext) return;

	scanner->start = scanner->current;

	char c = *scanner->current++;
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
	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
		while (isDigit(*scanner->current)) {
			scanner->current++;
		}
		setNext(scanner, token_Number);
		return;
	}

	fprintf(stderr, "unexpected '%c'\n", c);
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
