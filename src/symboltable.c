#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <arena/arena.h>
#include <box/box.h>

#include "rpl/posix.h"
#include "rpl/symboltable.h"

struct entry {
	char *key;
	size_t dist;
};

struct symboltable {
	struct entry *entries;
	size_t count, capacity;

	Arena keyArena;
};

static size_t hash(char *s)
{
	size_t h = 14695981039346656037U;

	for (; *s!= '\0'; s++) {
		h ^= *s;
		h *= 1099511628211;
	}

	return h;
}

Symboltable symboltable_create(void)
{
	Symboltable table = malloc(sizeof(*table));
	table->capacity = 8;
	table->count = 0;
	table->entries = calloc(table->capacity, sizeof(*table->entries));

	table->keyArena = arena_create();
	return table;
}

void symboltable_destroy(Symboltable table)
{
	arena_destroy(table->keyArena);

	free(table->entries);
	free(table);
}

static void addOwnedKey(Symboltable table, char *key)
{
	size_t idx = hash(key) % table->capacity;
	size_t dist = 0;

	for (;;) {
		if (table->entries[idx].key == NULL) {
			table->entries[idx].key = key;
			table->entries[idx].dist = dist;
			table->count++;
			return;
		}

		if (dist > table->entries[idx].dist) {
			char *tmpKey = table->entries[idx].key;
			size_t tmpDist = table->entries[idx].dist;

			table->entries[idx].key = key;
			table->entries[idx].dist = dist;

			key = tmpKey;
			dist = tmpDist;
		}

		idx = (idx + 1) % table->capacity;
		dist++;
	}
}

static void resize(Symboltable table)
{
	size_t i;

	size_t oldCapacity = table->capacity;
	struct entry *oldEntries = table->entries;

	table->capacity = oldCapacity * 2;
	table->count = 0;
	table->entries = calloc(table->capacity, sizeof(*table->entries));

	for (i = 0; i < oldCapacity; i++) {
		if (oldEntries[i].key == NULL) continue;

		addOwnedKey(table, oldEntries[i].key);
	}

	free(oldEntries);
}

static char *allocateKey(Symboltable table, char *key)
{
	return strcpy(arena_allocate(table->keyArena, strlen(key) + 1), key);
}

void symboltable_add(Symboltable table, char *key)
{
	if (table->count * 10 > table->capacity * 9) {
		resize(table);
	}

	addOwnedKey(table, allocateKey(table, key));
}

char *symboltable_get(Symboltable table, char *key)
{
	size_t idx = hash(key) % table->capacity;
	size_t dist = 0;

	for (;;) {
		char *k = table->entries[idx].key;

		if (k == NULL) return NULL;
		if (table->entries[idx].dist < dist) return NULL;

		if (strcmp(k, key) == 0) return k;

		idx = (idx + 1) % table->capacity;
		dist++;
	}
}

bool symboltable_contains(Symboltable table, char *key)
{
	return symboltable_get(table, key) != NULL;
}

void symboltable_display(Symboltable table)
{
	size_t i;

	for (i = 0; i < table->capacity; i++) {
		if (table->entries[i].key == NULL) continue;

		box_begin();
		puts(table->entries[i].key);
		box_end();
	}
}
