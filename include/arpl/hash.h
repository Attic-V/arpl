#ifndef arpl_HASH_H
#define arpl_HASH_H

#include <stddef.h>
#include <stdint.h>

/**
 * FNV-1a
 */
uint32_t getHash (void *data, size_t length);

#endif
