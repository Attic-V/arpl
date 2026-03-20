#include <string.h>

#include "arpl/token.h"

bool token_areEqual (struct token_token a, struct token_token b)
{
	if (a.length != b.length) {
		return false;
	}
	if (strncmp(a.lexeme, b.lexeme, a.length)) {
		return false;
	}
	return true;
}
