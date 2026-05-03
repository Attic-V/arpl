#ifndef rpl_SYMBOLTABLE_H
#define rpl_SYMBOLTABLE_H

#include <stdbool.h>

typedef struct symboltable *Symboltable;

Symboltable symboltable_create(void);
void symboltable_destroy(Symboltable table);

void symboltable_add(Symboltable table, char *key);
char *symboltable_get(Symboltable table, char *key);
bool symboltable_contains(Symboltable table, char *key);

void symboltable_display(Symboltable table);

#endif
