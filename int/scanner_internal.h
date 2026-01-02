#ifndef SCANNER_INTERNAL_H
#define SCANNER_INTERNAL_H

#include "token.h"

struct scanner_scanner {
	char *source;
	char *start;
	char *current;
	struct token_token next;
	bool hasNext;
	int row;
	int col;
};

#endif
