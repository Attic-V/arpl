#include <stdio.h>
#include <stdlib.h>

#include <box/box.h>

#include "rpl/hashtable.h"
#include "rpl/symboltable.h"

struct symboltable {
	Hashtable hashtable;
};

static void displayEntry(char *key)
{
	box_begin();
	puts(key);
	box_end();
}

Symboltable symboltable_create(void)
{
	Symboltable table = malloc(sizeof(*table));
	table->hashtable = hashtable_create(displayEntry);
	return table;
}

void symboltable_destroy(Symboltable table)
{
	hashtable_destroy(table->hashtable);
	free(table);
}

void symboltable_add(Symboltable table, char *key)
{
	hashtable_add(table->hashtable, key);
}

char *symboltable_get(Symboltable table, char *key)
{
	return hashtable_get(table->hashtable, key);
}

bool symboltable_contains(Symboltable table, char *key)
{
	return hashtable_contains(table->hashtable, key);
}

void symboltable_display(Symboltable table)
{
	hashtable_display(table->hashtable);
}
