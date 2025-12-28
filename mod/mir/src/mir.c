#include <stdio.h>
#include <stdlib.h>

struct mir_mir *mir_copy (struct mir_mir *mir)
{
	return mir->vtable->copy(mir);
}

void mir_destroy (struct mir_mir *mir)
{
	if (!mir) return;

	mir->vtable->destroy(mir);
}

void mir_display (struct mir_mir *mir)
{
	char *format = mir_format(mir);
	puts(format);
	free(format);
}

char *mir_format (struct mir_mir *mir)
{
	return mir->vtable->format(mir);
}
