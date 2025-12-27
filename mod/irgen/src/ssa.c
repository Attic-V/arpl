#include <stdlib.h>

static struct ssa_ssa *convert (struct tac_tac *tac)
{
	if (tac_isNumber(tac)) {
		return ssa_createNumber(tac_getNumberValue(tac));
	}

	abort();
}

struct ssa_ssa *irgen_getSsa (struct irgen_gen *gen)
{
	if (!gen->ssa) {
		struct tac_tac *tac = irgen_getTac(gen);
		gen->ssa = convert(tac);
		tac_destroy(tac);
	}

	return ssa_copy(gen->ssa);
}
