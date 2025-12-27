#include <stdlib.h>

struct irgen_gen *irgen_create (void)
{
	struct irgen_gen *gen = malloc(sizeof(struct irgen_gen));
	gen->parser = NULL;
	gen->hir = NULL;
	gen->mir = NULL;
	gen->tac = NULL;
	gen->ssa = NULL;
	return gen;
}

void irgen_destroy (struct irgen_gen *gen)
{
	free(gen);
}

void irgen_attach (struct irgen_gen *gen, struct parser_parser *parser)
{
	gen->parser = parser;
	gen->hir = NULL;
	gen->mir = NULL;
	gen->tac = NULL;
	gen->ssa = NULL;
}

void irgen_detach (struct irgen_gen *gen)
{
	gen->parser = NULL;
	hir_destroy(gen->hir);
	mir_destroy(gen->mir);
	tac_destroy(gen->tac);
	ssa_destroy(gen->ssa);
}
