#ifndef IRGEN_INTERNAL_H
#define IRGEN_INTERNAL_H

#include "irgen.h"

struct irgen_gen {
	struct parser_parser *parser;
	struct hir_hir *hir;
	struct mir_mir *mir;
	struct tac_tac *tac;
	struct ssa_ssa *ssa;
};

#endif
