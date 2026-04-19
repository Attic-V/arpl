#ifndef rpl_SYMBOL_TABLE_H
#define rpl_SYMBOL_TABLE_H

typedef struct symbolTable *SymbolTable;

SymbolTable symbolTable_create(void);
void symbolTable_destroy(SymbolTable table);

void symbolTable_add(SymbolTable table, char *identifier);

void symbolTable_display(SymbolTable table);

#endif
