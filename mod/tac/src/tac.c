#include <stdio.h>
#include <stdlib.h>

struct tac_tac *tac_copy (struct tac_tac *tac)
{
	return tac->vtable->copy(tac);
}

void tac_destroy (struct tac_tac *tac)
{
	if (!tac) return;

	tac->vtable->destroy(tac);
}

void tac_display (struct tac_tac *tac)
{
	char *format = tac_format(tac);
	puts(format);
	free(format);
}

char *tac_format (struct tac_tac *tac)
{
	return tac->vtable->format(tac);
}
