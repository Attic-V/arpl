#include <stdio.h>
#include <stdlib.h>

#include "token.h"

static char *get_type_string(enum token_type type)
{
	switch (type) {
	case token_eof: return "eof";
	}

	abort();
}

void print_token(struct token token)
{
	printf("%s\n", get_type_string(token.type));
}
