#ifndef ARENA_INTERNAL_H
#define ARENA_INTERNAL_H

#include <stddef.h>

struct arena_arena {
	char *base;
	size_t size;
	size_t used;
};

#endif
