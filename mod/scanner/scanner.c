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

static void queueToken (scanner_Scanner scanner)
{
	if (scanner->hasNext) return;

	char *start = scanner->current;

	if (*scanner->current == '\n') {
		scanner->current++;
		queueToken(scanner);
		return;
	}

	if (*scanner->current == ' ') {
		scanner->current++;
		queueToken(scanner);
		return;
	}

	if (*scanner->current == '\0') {
		scanner->next = token_create(token_Eof,
			start, scanner->current - start);
		scanner->hasNext = true;
		return;
	}

	if (*scanner->current == '+') {
		scanner->current++;
		scanner->next = token_create(token_Plus,
			start, scanner->current - start);
		scanner->hasNext = true;
		return;
	}

	if (isDigit(*scanner->current)) {
		while (isDigit(*scanner->current)) {
			scanner->current++;
		}
		scanner->next = token_create(token_Number,
			start, scanner->current - start);
		scanner->hasNext = true;
		return;
	}

	fprintf(stderr, "unexpected '%c'\n", *scanner->current++);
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
