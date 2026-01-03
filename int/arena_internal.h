#ifndef ARENA_INTERNAL_H
#define ARENA_INTERNAL_H

#include <stddef.h>

struct chunk {
	struct chunk *next;
	size_t size;
	size_t used;
	unsigned char data[];
};

struct arena_arena {
	struct chunk *head;
};

#endif
