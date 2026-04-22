#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <box/box.h>

#include "rpl/symbol_table.h"

struct symbol {
	enum symbolType {
		symbol_function
	} type;
	union {
		struct symbol_function function;
	} as;
};

struct entry {
	char *key;
	struct symbol symbol;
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

static void add(SymbolTable table, char *key, struct symbol symbol)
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

static struct entry *get(SymbolTable table, char *key)
{
	unsigned long h = hash(key) % table->cap;
	struct entry *e;

	for (e = table->entries[h]; e != NULL; e = e->next) {
		if (strcmp(e->key, key) == 0) return e;
	}

	return NULL;
}

void symbolTable_addFunction(
	SymbolTable table,
	char *key, struct symbol_function symbol
)
{
	struct symbol s;
	s.type = symbol_function;
	s.as.function = symbol;
	add(table, key, s);
}

bool symbolTable_containsFunction(SymbolTable table, char *key)
{
	struct entry *entry = get(table, key);
	return entry != NULL && entry->symbol.type == symbol_function;
}

static void displaySymbol (struct symbol symbol)
{
	switch (symbol.type) {
	case symbol_function: symbol_displayFunction(symbol.as.function); break;
	}
}

static void displayEntry (struct entry *entry)
{
	box_begin();
	displaySymbol(entry->symbol);
	box_end();
}

void symbolTable_display(SymbolTable table)
{
	int i;

	for (i = 0; i < table->cap; i++) {
		struct entry *e;

		for (e = table->entries[i]; e != NULL; e = e->next) {
			displayEntry(table->entries[i]);
		}
	}
}
