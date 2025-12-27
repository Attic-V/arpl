#ifndef IRGEN_API_H
#define IRGEN_API_H

#include "hir.h"
#include "mir.h"
#include "parser.h"
#include "ssa.h"
#include "tac.h"

struct irgen_gen;

struct irgen_gen *irgen_create (void);
void irgen_destroy (struct irgen_gen *gen);
void irgen_attach (struct irgen_gen *gen, struct parser_parser *parser);
void irgen_detach (struct irgen_gen *gen);

struct hir_hir *irgen_getHir (struct irgen_gen *gen);
struct mir_mir *irgen_getMir (struct irgen_gen *gen);
struct tac_tac *irgen_getTac (struct irgen_gen *gen);
struct ssa_ssa *irgen_getSsa (struct irgen_gen *gen);

#endif
