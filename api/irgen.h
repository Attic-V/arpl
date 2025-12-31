#ifndef IRGEN_API_H
#define IRGEN_API_H

#include "hir.h"
#include "mir.h"
#include "parser.h"
#include "ssa.h"
#include "tac.h"

/**
 * \defgroup irgen_api IR Gen API
 * \brief IR generation
 */

/**
 * \brief Generator Type
 * \ingroup irgen_api
 */
typedef struct irgen_gen *irgen_Gen;

/**
 * \brief Create a generator.
 * \ingroup irgen_api
 *
 * \return generator
 */
irgen_Gen irgen_create (void);

/**
 * \brief destroy a generator
 * \ingroup irgen_api
 *
 * \param gen Generator
 */
void irgen_destroy (irgen_Gen gen);

/**
 * \brief Attach a generator to a parser.
 * \ingroup irgen_api
 *
 * \param gen generator
 * \param parser parser
 *
 * \attention This does not transfer ownership of the parser to the generator.
 * See \ref ownership for more information.
 */
void irgen_attach (irgen_Gen gen, struct parser_parser *parser);

/**
 * \brief Detach a generator from the parser that it is attached to.
 * \ingroup irgen_api
 *
 * \param gen generator
 */
void irgen_detach (irgen_Gen gen);

/**
 * \brief Get the next unconsumed HIR instruction from a generator.
 * \ingroup irgen_api
 *
 * \param gen The generator to get the instruction from.
 * \return HIR instruction.
 *
 * \note The instruction must be destroyed with `hir_destroy()`.
 */
hir_Hir irgen_getHir (irgen_Gen gen);

/**
 * \brief Get the next unconsumed MIR instruction from a generator.
 * \ingroup irgen_api
 *
 * \param gen The generator to get the instruction from.
 * \return MIR instruction.
 *
 * \note The instruction must be destroyed with `mir_destroy()`.
 */
struct mir_mir *irgen_getMir (irgen_Gen gen);

/**
 * \brief Get the next unconsumed TAC instruction from a generator.
 * \ingroup irgen_api
 *
 * \param gen The generator to get the instruction from.
 * \return TAC instruction.
 *
 * \note The instruction must be destroyed with `tac_destroy()`.
 */
struct tac_tac *irgen_getTac (irgen_Gen gen);

/**
 * \brief Get the next unconsumed SSA instruction from a generator.
 * \ingroup irgen_api
 *
 * \param gen The generator to get the instruction from.
 * \return SSA instruction.
 *
 * \note The instruction must be destroyed with `ssa_destroy()`.
 */
struct ssa_ssa *irgen_getSsa (irgen_Gen gen);

#endif
