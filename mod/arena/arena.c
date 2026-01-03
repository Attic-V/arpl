#include "arena.h"
#include "arena_internal.h"

#include <stdlib.h>

#define DEFAULT_CHUNK_SIZE 4096

arena_Arena arena_create (void)
{
	arena_Arena arena = malloc(sizeof(*arena));
	arena->head = NULL;
	return arena;
}

void arena_destroy (arena_Arena arena)
{
	struct chunk *chunk = arena->head;
	while (chunk) {
		struct chunk *next = chunk->next;
		free(chunk);
		chunk = next;
	}
	free(arena);
}

static struct chunk *createChunk (size_t minSize)
{
	size_t size = DEFAULT_CHUNK_SIZE;
	if (size < minSize) {
		size = minSize;
	}

	struct chunk *chunk = malloc(sizeof(*chunk) + size);
	chunk->next = NULL;
	chunk->size = size;
	chunk->used = 0;
	return chunk;
}

void *arena_alloc (arena_Arena arena, size_t size)
{
	size_t align = sizeof(void *);
	size_t alignedSize = (size + align - 1) & ~(align - 1);

	struct chunk *chunk = arena->head;
	if (!chunk || chunk->size - chunk->used < alignedSize) {
		struct chunk *new = createChunk(alignedSize);
		new->next = chunk;
		arena->head = new;
		chunk = new;
	}

	void *mem = chunk->data + chunk->used;
	chunk->used += alignedSize;
	return mem;
}
