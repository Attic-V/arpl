#ifndef rpl_VECTOR_BUILDER_H
#define rpl_VECTOR_BUILDER_H

#include <arena/arena.h>

typedef struct vectorBuilder *VectorBuilder;

VectorBuilder vectorBuilder_create (void);
void vectorBuilder_destroy (VectorBuilder builder);

void vectorBuilder_append (VectorBuilder builder, void *element);
void **vectorBuilder_freeze (VectorBuilder builder, Arena arena, int *length);

#endif
