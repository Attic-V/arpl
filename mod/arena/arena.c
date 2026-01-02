#include "arena.h"
#include "arena_internal.h"

#include <stdlib.h>

arena_Arena arena_create (void)
{
	arena_Arena arena = malloc(sizeof(*arena));
	arena->size = 1;
	arena->used = 0;
	arena->base = malloc(arena->size);
	return arena;
}

void arena_destroy (arena_Arena arena)
{
	free(arena->base);
	free(arena);
}

static void extend (arena_Arena arena, size_t size)
{
	while (arena->size - arena->used < size) {
		arena->base = realloc(arena->base, arena->size *= 2);
	}
}

void *arena_alloc (arena_Arena arena, size_t size)
{
	extend(arena, size);

	void *mem = arena->base + arena->used;
	arena->used += size;
	return mem;
}
