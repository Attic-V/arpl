#include "scanner_internal.h"

#include <stdlib.h>
#include <string.h>

scanner_Scanner scanner_create (FILE *stream)
{
	struct scanner_scanner *scanner = malloc(sizeof(struct scanner_scanner));
	scanner->stream = stream;
	return scanner;
}

void scanner_destroy (struct scanner_scanner *scanner)
{
	fclose(scanner->stream);
	free(scanner);
}

struct token_token *scanner_getToken (struct scanner_scanner *scanner)
{
	int c = fgetc(scanner->stream);
	ungetc(c, scanner->stream);

	if (c == EOF) {
		fgetc(scanner->stream);
		return token_createEof();
	}

	if (c == '\n') {
		fgetc(scanner->stream);
		return scanner_getToken(scanner);
	}

	if ('0' <= c && c <= '9') {
		int value = 0;
		for (; '0' <= c && c <= '9'; c = fgetc(scanner->stream)) {
			fgetc(scanner->stream);
			value *= 10;
			value += c - '0';
		}
		return token_createNumber(value);
	}

	fprintf(stderr, "unexpected '%c'\n", fgetc(scanner->stream));
	return scanner_getToken(scanner);
}

