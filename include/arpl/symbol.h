#ifndef arpl_SYMBOL_H
#define arpl_SYMBOL_H

#include "data_type.h"
#include "token.h"

typedef struct {
	struct token_token identifier;
	DataType *type;
	size_t n;
	size_t physicalIndex;
} Symbol;

Symbol *symbol_init (struct token_token identifier, DataType *type);

#endif
