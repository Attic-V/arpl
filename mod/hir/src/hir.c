#include <stdio.h>
#include <stdlib.h>

struct hir_hir *hir_copy (struct hir_hir *hir)
{
	return hir->vtable->copy(hir);
}

void hir_destroy (struct hir_hir *hir)
{
	if (!hir) return;

	hir->vtable->destroy(hir);
}

void hir_display (struct hir_hir *hir)
{
	char *format = hir_format(hir);
	puts(format);
	free(format);
}

char *hir_format (struct hir_hir *hir)
{
	return hir->vtable->format(hir);
}
