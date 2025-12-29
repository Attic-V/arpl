#ifndef EMITTER_API_H
#define EMITTER_API_H

#include <stdio.h>

#include "irgen.h"

/**
 * @defgroup emitter_api Emitter API
 * @brief Backend code generation.
 *
 * The Emitter API provides tools for code generation.
 */

/**
 * @defgroup emitter_types Types
 * @ingroup emitter_api
 * @brief Types used to interact with the Emitter API.
 */

/**
 * @defgroup emitter_core Core
 * @ingroup emitter_api
 * @brief Functions for managing Emitter Lifecycles.
 */

/**
 * @defgroup emitter_utilities Utilities
 * @ingroup emitter_api
 * @brief Functions for interacting with Emitters.
 */

/**
 * @brief Emitter type.
 * @ingroup emitter_types
 */
typedef struct emitter_emitter *emitter_Emitter;

/**
 * @brief Create a C Emitter.
 * @ingroup emitter_core
 *
 * @return The created Emitter.
 */
emitter_Emitter emitter_createCEmitter (void);

/**
 * @brief Destroy an emitter.
 * @ingroup emitter_core
 *
 * @param emitter The emitter to destroy.
 */
void emitter_destroy (emitter_Emitter emitter);

/**
 * @brief Attach an emitter to an IR generator.
 * @ingroup emitter_utilities
 *
 * @param emitter The emitter to attach.
 * @param gen The generator to attach to.
 *
 * @note Attaching an emitter to a generator does not transfer ownership in any
 * way. See @ref ownership for more information.
 */
void emitter_attach (emitter_Emitter emitter, struct irgen_gen *gen);

/**
 * @brief Detach an emitter from an IR generator.
 * @ingroup emitter_utilities
 *
 * @param emitter The emitter to detach
 */
void emitter_detach (emitter_Emitter emitter);

/**
 * @brief Set the file target for an emitter.
 * @ingroup emitter_utilities
 *
 * @param emitter
 * @param stream The file stream to target.
 */
void emitter_target (emitter_Emitter emitter, FILE *stream);

/**
 * @brief Write target code to the target.
 * @ingroup emitter_utilities
 *
 * Cause an emitter to read IR from the generator it's attached to and write the
 * translated target code to the target file stream.
 *
 * @param emitter
 */
void emitter_emit (emitter_Emitter emitter);

#endif
