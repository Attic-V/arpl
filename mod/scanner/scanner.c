#include "scanner_internal.h"

#include <stdlib.h>
#include <string.h>

scanner_Scanner scanner_create (FILE *stream)
{
	struct scanner_scanner *scanner = malloc(sizeof(struct scanner_scanner));
	scanner->stream = stream;
	scanner->nextToken = NULL;
	return scanner;
}

void scanner_destroy (struct scanner_scanner *scanner)
{
	fclose(scanner->stream);
	token_destroy(scanner->nextToken);
	free(scanner);
}

static void queueToken (scanner_Scanner scanner)
{
	int c = fgetc(scanner->stream);
	ungetc(c, scanner->stream);

	if (c == EOF) {
		fgetc(scanner->stream);
		scanner->nextToken = token_createEof();
		return;
	}

	if (c == '\n' || c == ' ') {
		fgetc(scanner->stream);
		queueToken(scanner);
		return;
	}

	if ('0' <= c && c <= '9') {
		int value = 0;
		for (; '0' <= c && c <= '9'; c = fgetc(scanner->stream)) {
			fgetc(scanner->stream);
			value *= 10;
			value += c - '0';
		}
		scanner->nextToken = token_createNumber(value);
		return;
	}

	if (c == '+') {
		fgetc(scanner->stream);
		scanner->nextToken = token_createPlus();
		return;
	}

	fprintf(stderr, "unexpected '%c'\n", fgetc(scanner->stream));
	queueToken(scanner);
}

token_Token scanner_peekToken (scanner_Scanner scanner)
{
	if (!scanner->nextToken) {
		queueToken(scanner);
	}

	return token_copy(scanner->nextToken);
}

token_Token scanner_getToken (scanner_Scanner scanner)
{
	if (!scanner->nextToken) {
		queueToken(scanner);
	}

	token_Token token = scanner->nextToken;
	scanner->nextToken = NULL;
	return token;
}

void scanner_consumeToken (scanner_Scanner scanner)
{
	if (!scanner->nextToken) {
		queueToken(scanner);
	}

	token_destroy(scanner->nextToken);
	scanner->nextToken = NULL;
}
