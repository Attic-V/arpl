#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <arena/arena.h>

#include "rpl/posix.h"
#include "rpl/hashtable.h"

struct entry {
	char *key;
	size_t dist;
};

struct hashtable {
	struct entry *entries;
	size_t count, capacity;

	Arena keyArena;

	void (*displayEntry)(char *key);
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

Hashtable hashtable_create(void (*fnDisplayEntry)(char *key))
{
	Hashtable table = malloc(sizeof(*table));
	table->capacity = 8;
	table->count = 0;
	table->entries = calloc(table->capacity, sizeof(*table->entries));

	table->keyArena = arena_create();

	table->displayEntry = fnDisplayEntry;
	return table;
}

void hashtable_destroy(Hashtable table)
{
	arena_destroy(table->keyArena);

	free(table->entries);
	free(table);
}

static void addOwnedKey(Hashtable table, char *key)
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

static void resize(Hashtable table)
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

static char *allocateKey(Hashtable table, char *key)
{
	return strcpy(arena_allocate(table->keyArena, strlen(key) + 1), key);
}

void hashtable_add(Hashtable table, char *key)
{
	if (table->count * 10 > table->capacity * 9) {
		resize(table);
	}

	addOwnedKey(table, allocateKey(table, key));
}

char *hashtable_get(Hashtable table, char *key)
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

bool hashtable_contains(Hashtable table, char *key)
{
	return hashtable_get(table, key) != NULL;
}

void hashtable_display(Hashtable table)
{
	size_t i;

	for (i = 0; i < table->capacity; i++) {
		char *key = table->entries[i].key;

		if (key == NULL) continue;

		table->displayEntry(key);
	}
}
