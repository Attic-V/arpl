#include <stdlib.h>

static struct mir_mir *convert (struct hir_hir *hir)
{
	if (hir_isNumber(hir)) {
		return mir_createNumber(hir_getNumberValue(hir));
	}

	abort();
}

struct mir_mir *irgen_getMir (struct irgen_gen *gen)
{
	if (!gen->mir) {
		struct hir_hir *hir = irgen_getHir(gen);
		gen->mir = convert(hir);
		hir_destroy(hir);
	}

	return mir_copy(gen->mir);
}
