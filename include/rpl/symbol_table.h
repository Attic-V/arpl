#ifndef rpl_SYMBOL_TABLE_H
#define rpl_SYMBOL_TABLE_H

#include <stdbool.h>

typedef struct symbolTable *SymbolTable;

SymbolTable symbolTable_create(void);
void symbolTable_destroy(SymbolTable table);

void symbolTable_add(SymbolTable table, char *key);
char *symbolTable_get(SymbolTable table, char *key);
bool symbolTable_contains(SymbolTable table, char *key);

void symbolTable_display(SymbolTable table);

#endif
