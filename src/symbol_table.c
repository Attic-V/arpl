#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/symbol_table.h"

struct symbolTable {
	char **symbols;
	int count, cap;
};

SymbolTable symbolTable_create(void)
{
	SymbolTable table = malloc(sizeof(*table));
	table->count = 0;
	table->symbols = malloc(sizeof(*table->symbols) * (table->cap = 1));
	return table;
}

void symbolTable_destroy(SymbolTable table)
{
	int i;

	for (i = 0; i < table->count; i++) {
		free(table->symbols[i]);
	}

	free(table->symbols);
	free(table);
}

void symbolTable_add(SymbolTable table, char *identifier)
{
	if (table->count == table->cap) {
		table->symbols = realloc(
			table->symbols,
			sizeof(*table->symbols) * (table->cap *= 2)
		);
	}

	table->symbols[table->count] = malloc(strlen(identifier) + 1);
	strcpy(table->symbols[table->count], identifier);
	table->count++;
}

void symbolTable_display(SymbolTable table)
{
	int i;

	for (i = 0; i < table->count; i++) {
		printf("%s\n", table->symbols[i]);
	}
}
