#include <stdlib.h>

static struct tac_tac *convert (struct mir_mir *mir)
{
	if (mir_isNumber(mir)) {
		return tac_createNumber(mir_getNumberValue(mir));
	}

	abort();
}

struct tac_tac *irgen_getTac (struct irgen_gen *gen)
{
	if (!gen->tac) {
		struct mir_mir *mir = irgen_getMir(gen);
		gen->tac = convert(mir);
		mir_destroy(mir);
	}

	return tac_copy(gen->tac);
}
