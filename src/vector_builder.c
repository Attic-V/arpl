#include <stdlib.h>
#include <string.h>

#include "rpl/vector_builder.h"

struct vectorBuilder {
	int count, cap;
	void **elems;
};

VectorBuilder vectorBuilder_create (void)
{
	VectorBuilder builder = malloc(sizeof(*builder));
	builder->count = 0;
	builder->elems = malloc(sizeof(*builder->elems) * (builder->cap = 1));
	return builder;
}

void vectorBuilder_destroy (VectorBuilder builder)
{
	free(builder->elems);
	free(builder);
}

void vectorBuilder_append (VectorBuilder builder, void *element)
{
	if (builder->count == builder->cap) {
		builder->elems = realloc(
			builder->elems,
			sizeof(*builder->elems) * (builder->cap *= 2)
		);
	}

	builder->elems[builder->count++] = element;
}

void **vectorBuilder_freeze (VectorBuilder builder, Arena arena, int *length)
{
	void **vector = arena_allocate(arena, sizeof(*vector) * builder->count);
	memcpy(vector, builder->elems, sizeof(*vector) * builder->count);
	*length = builder->count;
	return vector;
}
