#ifndef rpl_SYMBOL_TABLE_H
#define rpl_SYMBOL_TABLE_H

#include <stdbool.h>

#include "rpl/symbol.h"

typedef struct symbolTable *SymbolTable;

SymbolTable symbolTable_create(void);
void symbolTable_destroy(SymbolTable table);

void symbolTable_addFunction(
	SymbolTable table,
	char *key, struct symbol_function symbol
);

bool symbolTable_containsFunction(SymbolTable table, char *key);

void symbolTable_display(SymbolTable table);

#endif
