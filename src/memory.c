#include <arena/arena.h>

#include "rpl/data.h"
#include "rpl/memory.h"

static Arena arena = NULL;

void *mem_alloc (size_t size)
{
	if (arena == NULL) {
		arena = arena_create();
	}
	return arena_allocate(arena, size);
}

void mem_free (void)
{
	if (arena == NULL) {
		return;
	}
	arena_destroy(arena);
}
