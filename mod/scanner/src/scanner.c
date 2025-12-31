#include <string.h>

struct scanner_scanner *scanner_create (void)
{
	struct scanner_scanner *scanner = malloc(sizeof(struct scanner_scanner));

	scanner->reader = NULL;

	return scanner;
}

void scanner_destroy (struct scanner_scanner *scanner)
{
	free(scanner);
}

void scanner_attach (struct scanner_scanner *scanner, struct file_reader *reader)
{
	scanner->reader = reader;
}

void scanner_detach (struct scanner_scanner *scanner)
{
	scanner->reader = NULL;
}

struct token_token *scanner_getToken (struct scanner_scanner *scanner)
{
	int c = file_peekChar(scanner->reader);

	if (c == EOF) {
		file_getChar(scanner->reader);
		return token_createEof();
	}

	if (c == '\n') {
		file_getChar(scanner->reader);
		return token_createNewline();
	}

	if ('0' <= c && c <= '9') {
		int value = 0;
		for (; '0' <= c && c <= '9'; c = file_peekChar(scanner->reader)) {
			file_getChar(scanner->reader);
			value *= 10;
			value += c - '0';
		}
		return token_createNumber(value);
	}

	fprintf(stderr, "unexpected '%c'\n", file_getChar(scanner->reader));
	return scanner_getToken(scanner);
}

