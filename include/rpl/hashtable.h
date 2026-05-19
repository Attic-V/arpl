#ifndef rpl_HASHTABLE_H
#define rpl_HASHTABLE_H

#include <stdbool.h>

typedef struct hashtable *Hashtable;

Hashtable hashtable_create(void (*fnDisplayEntry)(char *key));
void hashtable_destroy(Hashtable table);

void hashtable_add(Hashtable table, char *key);
char *hashtable_get(Hashtable table, char *key);
bool hashtable_contains(Hashtable table, char *key);

void hashtable_display(Hashtable table);

#endif
