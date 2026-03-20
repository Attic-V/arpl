#include "arpl/memory.h"
#include "arpl/symbol.h"

Symbol *symbol_init (struct token_token identifier, DataType *type)
{
	Symbol *symbol = mem_alloc(sizeof(*symbol));
	symbol->n = ~0;
	symbol->identifier = identifier;
	symbol->type = type;
	return symbol;
}
