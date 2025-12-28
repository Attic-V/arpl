#include <stdio.h>
#include <stdlib.h>

struct ssa_ssa *ssa_copy (struct ssa_ssa *ssa)
{
	return ssa->vtable->copy(ssa);
}

void ssa_destroy (struct ssa_ssa *ssa)
{
	if (!ssa) return;

	ssa->vtable->destroy(ssa);
}

void ssa_display (struct ssa_ssa *ssa)
{
	char *format = ssa_format(ssa);
	puts(format);
	free(format);
}

char *ssa_format (struct ssa_ssa *ssa)
{
	return ssa->vtable->format(ssa);
}
