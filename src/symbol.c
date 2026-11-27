#include <stdlib.h>

#include "symbol.h"

Symbol *symbol_init (Token identifier, DataType *type)
{
	Symbol *symbol = malloc(sizeof(*symbol));
	symbol->n = ~0;
	symbol->identifier = identifier;
	symbol->type = type;
	return symbol;
}
