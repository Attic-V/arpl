#ifndef arpl_TABLE_H
#define arpl_TABLE_H

#include <stdbool.h>

#include "symbol.h"

typedef struct Table Table;

Table *table_init (int capacity);
void table_free (Table *table);
bool table_add (Table *table, Symbol *symbol);
Symbol *table_get (Table *table, struct token_token identifier);

#endif
