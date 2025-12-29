#ifndef CST_API_H
#define CST_API_H

#include "token.h"

/**
 * @defgroup cst_api CST API
 * @brief Tools for modeling CSTs.
 *
 * The CST API provides tools for creating, inspecting, and manipulating
 * concrete syntax trees.
 */

/**
 * @defgroup cst_types Types
 * @ingroup cst_api
 * @brief Data types used to interact with the CST API.
 *
 * This group defines the types that represent CSTs. Clients should treat these
 * types as handles and only interact with them by using functions provided by
 * the API.
 */

/**
 * @defgroup cst_core Core
 * @ingroup cst_api
 * @brief Functions for managing CST lifecycles.
 *
 * Core functions provide lifecycle operations for CSTs such as constructors and
 * destructors. Anything that manages the existence of a CST is part of Core.
 */

/**
 * @defgroup cst_utilities Utilities
 * @ingroup cst_api
 * @brief Functions for general management of CSTs.
 *
 * Utilities allow clients to interact with CSTs and query their properties and
 * states.
 */

/**
 * @brief CST type.
 * @ingroup cst_types
 *
 * Represents a node in a CST. Use the API functions to interact with nodes.
 */
typedef struct cst_cst *cst_Cst;

/**
 * @brief Create a number literal CST.
 * @ingroup cst_core
 *
 * @param token A token representing the number literal.
 * @return The newly created CST.
 *
 * @warning By passing a token to this constructor you are giving ownership of
 * it to the resulting CST. See @ref ownership for more details.
 */
cst_Cst cst_createNumberLiteral (struct token_token *token);

/**
 * @brief Create an unexpected token CST.
 * @ingroup cst_core
 *
 * @param token The unexpected token.
 * @return The newly created CST.
 *
 * @warning By passing a token to this constructor you are transferring
 * ownership of it to the resulting CST. See @ref ownership for more
 * information.
 */
cst_Cst cst_createUnexpectedToken (struct token_token *token);

/**
 * @brief Deep copy a CST.
 * @ingroup cst_core
 *
 * @param cst The CST to copy.
 * @return A new CST.
 */
cst_Cst cst_copy (cst_Cst cst);

/**
 * @brief Destroy a CST.
 * @ingroup cst_core
 *
 * @param cst The CST to destroy.
 */
void cst_destroy (cst_Cst cst);

/**
 * @brief Write a formatted CST to stdout.
 * @ingroup cst_utilities
 *
 * @param cst The CST to display.
 *
 * @note Output format is implementation-defined is subject to change.
 */
void cst_display (cst_Cst cst);

/**
 * @brief Format a CST.
 * @ingroup cst_utilities
 *
 * @param cst The CST to format.
 * @return A newly allocated string containing the formatted CST.
 *
 * @attention The output format is implementation-defined and is subject to
 * change.
 * @warning The returned string must be freed with free().
 */
char *cst_format (cst_Cst cst);

/**
 * @brief Check if a CST represents a number literal.
 * @ingroup cst_utilities
 *
 * @param cst The CST to query.
 * @return true if the CST is a number literal and false otherwise.
 */
bool cst_isNumberLiteral (cst_Cst cst);

/**
 * @brief Check if a CST represents an unexpected token.
 * @ingroup cst_utilities
 *
 * @param cst The CST to query.
 * @return true if the CST is an unexpected token and false otherwise.
 */
bool cst_isUnexpectedToken (cst_Cst cst);

/**
 * @brief Get the number value of a Number Literal CST.
 * @ingroup cst_utilities
 *
 * @param cst The CST to query.
 * @return The value stored in the CST.
 *
 * @warning Behavior is undefined if the CST is not a number literal. Use
 * cst_isNumberLiteral() to check its type.
 */
int cst_getNumberLiteralValue (cst_Cst cst);

#endif
