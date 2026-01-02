#include "token.h"

#include <stdlib.h>

char *token_getTypeLabel (enum token_type type)
{
	switch (type) {
	case token_Eof: return "Eof";
	case token_Number: return "Number";
	case token_Plus: return "Plus";
	case token_Minus: return "Minus";
	case token_Star: return "Star";
	}

	abort();
}
