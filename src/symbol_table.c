#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/symbol_table.h"

struct entry {
	char *key;
	struct symbol_symbol symbol;
	struct entry *next;
};

struct symbolTable {
	struct entry **entries;
	int count, cap;
};

static unsigned long hash(char *string)
{
	unsigned long hash = 14695981039346656037U;

	for (; *string != '\0'; string++) {
		hash ^= *string;
		hash *= 1099511628211;
	}

	return hash;
}

SymbolTable symbolTable_create(void)
{
	SymbolTable table = malloc(sizeof(*table));
	table->count = 0;
	table->entries = calloc(table->cap = 8, sizeof(*table->entries));
	return table;
}

void symbolTable_destroy(SymbolTable table)
{
	int i;

	for (i = 0; i < table->cap; i++) {
		struct entry *e = table->entries[i];

		while (e != NULL) {
			struct entry *next = e->next;
			free(e->key);
			free(e);
			e = next;
		}
	}

	free(table->entries);
	free(table);
}

static void grow(SymbolTable table)
{
	int i;

	struct entry **oldEntries = table->entries;
	int oldCap = table->cap;
	int newCap = oldCap * 2;

	table->entries = calloc(newCap, sizeof(*table->entries));
	table->cap = newCap;
	table->count = 0;

	for (i = 0; i < oldCap; i++) {
		struct entry *e = oldEntries[i];
		while (e != NULL) {
			struct entry *next = e->next;

			unsigned long h = hash(e->key) % newCap;
			e->next = table->entries[h];
			table->entries[h] = e;
			table->count++;
			e = next;
		}
	}

	free(oldEntries);
}

void symbolTable_add(
	SymbolTable table,
	char *key,
	struct symbol_symbol symbol
)
{
	unsigned long h;
	struct entry *e;

	if (table->count * 2 + 2 > table->cap) {
		grow(table);
	}

	h = hash(key) % table->cap;
	e = table->entries[h];

	while (e != NULL) {
		if (strcmp(e->key, key) == 0) {
			e->symbol = symbol;
			return;
		}

		e = e->next;
	}

	e = malloc(sizeof(*e));
	e->key = strcpy(malloc(strlen(key) + 1), key);
	e->symbol = symbol;
	e->next = table->entries[h];
	table->entries[h] = e;
	table->count++;
}

void symbolTable_display(SymbolTable table)
{
	int i;

	printf("[count %d, cap %d]\n", table->count, table->cap);

	for (i = 0; i < table->cap; i++) {
		struct entry *e = table->entries[i];
		if (e == NULL) continue;

		while (e != NULL) {
			printf("%-15s ", e->key);
			symbol_display(e->symbol);
			e = e->next;
		}
	}
}
