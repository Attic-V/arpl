#include "token.h"

#include <stdio.h>
#include <stdlib.h>

char *token_getTypeLabel (enum token_type type)
{
	switch (type) {
	case token_Eof: return "Eof";
	case token_Number: return "Number";
	case token_Plus: return "Plus";
	case token_Minus: return "Minus";
	case token_Star: return "Star";
	case token_LParen: return "LParen";
	case token_RParen: return "RParen";
	case token_Semicolon: return "Semicolon";
	}

	abort();
}

void token_display (struct token_token token)
{
	printf("%d,%d %s '%.*s'\n",
		token.row, token.col,
		token_getTypeLabel(token.type),
		token.length, token.lexeme
	);
}
