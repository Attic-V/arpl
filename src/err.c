#include <stdarg.h>
#include <stdio.h>

#include "arpl/err.h"
#include "arpl/token.h"

void err (struct token_token location, char *format, ...)
{
	va_list args;
	va_start(args, format);
	verr(location, format, args);
	va_end(args);
}

void verr (struct token_token location, char *format, va_list args)
{
	if (location.type != token_eof) {
		fprintf(stderr, "%d: ", location.line);
	}
	fprintf(stderr, "error at ");
	if (location.type == token_eof) {
		fprintf(stderr, "EOF");
	} else {
		fprintf(stderr, "'%.*s'", location.length, location.lexeme);
	}
	fprintf(stderr, ": ");
	vfprintf(stderr, format, args);
	fprintf(stderr, "\n");
}
