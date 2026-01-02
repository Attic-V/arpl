#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct arena_arena *arena_Arena;

arena_Arena arena_create (void);
void arena_destroy (arena_Arena arena);

void *arena_alloc (arena_Arena arena, size_t size);

#endif
