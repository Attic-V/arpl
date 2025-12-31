#ifndef HIR_API_H
#define HIR_API_H

/**
 * @defgroup hir_api HIR API
 * @brief High Intermediate Representation.
 */

/**
 * @defgroup hir_types Types
 * @ingroup hir_api
 */

/**
 * @defgroup hir_functions Functions
 * @ingroup hir_api
 */

/**
 * @brief HIR
 * @ingroup hir_types
 */
typedef struct hir_hir *hir_Hir;

/**
 * @brief Create a number.
 * @ingroup hir_functions
 *
 * @param value The number.
 * @return HIR.
 */
hir_Hir hir_createNumber (int value);

/**
 * @brief Deep copy a HIR object.
 * @ingroup hir_functions
 *
 * @param hir
 * @return copy
 */
hir_Hir hir_copy (hir_Hir hir);

/**
 * @brief Destroy HIR object.
 * @ingroup hir_functions
 *
 * @param hir
 */
void hir_destroy (hir_Hir hir);

/**
 * @brief Write a formatted HIR instruction to stdout.
 * @ingroup hir_functions
 *
 * @param hir
 */
void hir_display (hir_Hir hir);

/**
 * @brief Format a HIR instruction as a string.
 * @ingroup hir_functions
 *
 * @param hir
 * @return The formatted string.
 *
 * @warning The returned string must be freed with `free()`.
 */
char *hir_format (hir_Hir hir);

/**
 * @brief Check if a HIR instruction is a number.
 * @ingroup hir_functions
 *
 * @param hir
 * @return `true` if it is a number and `false` otherwise.
 */
bool hir_isNumber (hir_Hir hir);

/**
 * @brief Get the number value of a HIR number instruction.
 * @ingroup hir_functions
 *
 * @param hir
 * @return The value stored in the instruction.
 *
 * @warning Using this on a non-number HIR instruction will result in undefined
 * behavior. Use hir_isNumber() first to verify the HIR instruction type.
 */
int hir_getNumberValue (hir_Hir hir);

#endif
