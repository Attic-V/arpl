#include <stdio.h>
#include <stdlib.h>

#include "token.h"

char *get_token_type_str(enum token_type type)
{
	switch (type) {
	case token_eof: return "eof";
	case token_identifier: return "identifier";
	case token_fn: return "fn";
	case token_lparen: return "lparen";
	case token_rparen: return "rparen";
	case token_lbrace: return "lbrace";
	case token_rbrace: return "rbrace";
	case token_return: return "return";
	case token_ulong: return "ulong";
	case token_semicolon: return "semicolon";
	case token_number: return "number";
	}

	abort();
}
