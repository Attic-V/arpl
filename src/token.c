#include <stdio.h>
#include <stdlib.h>

#include "token.h"

char *get_token_type_str(enum token_type type)
{
	switch (type) {
	case token_eof: return "eof";
	case token_identifier: return "identifier";
	case token_fn: return "fn";
	}

	abort();
}
