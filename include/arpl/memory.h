#ifndef arpl_MEMORY_H
#define arpl_MEMORY_H

#include <stddef.h>

void *mem_alloc (size_t size);
void *mem_realloc (void *ptr, size_t size);
void mem_free (void);

#endif
