#ifndef AST_API_H
#define AST_API_H

/**
 * @defgroup ast_api AST API
 * @brief Tools for working with ASTs.
 *
 * The AST API provides tools for creating, manipulating, and inspecting
 * abstract syntax trees.
 */

/**
 * @defgroup ast_types Types
 * @ingroup ast_api
 * @brief Data types used for interacting with the AST API.
 *
 * This group defines the types that represent AST nodes. Clients should treat
 * these types as handles and interact with them only through functions provided
 * by the API.
 */

/**
 * @defgroup ast_core Core
 * @ingroup ast_api
 * @brief Essential functions for managing AST lifecycles.
 *
 * Core functions are the backbone of the API. They provide lifecycle operations
 * for ASTs such as constructors and destructors. Anything that fundamentally
 * manages the existence of an AST is part of Core.
 */

/**
 * @defgroup ast_utilities Utilities
 * @ingroup ast_api
 * @brief Functions for general handling of ASTs.
 *
 * Utility functions allow clients to interact with AST nodes and query their
 * properties and states.
 */

/**
 * @brief Opaque AST type.
 * @ingroup ast_types
 *
 * Represents a node in an abstract syntax tree. The internal structure is
 * hidden; use the API functions to manipulate and inspect nodes.
 */
typedef struct ast_ast *ast_Ast;

/**
 * @brief Create an AST object representing a number.
 * @ingroup ast_core
 *
 * @param value The integer value to store in the AST node.
 * @return The newly created AST node.
 */
ast_Ast ast_createNumber (int value);

/**
 * @brief Create a deep copy of an AST.
 * @ingroup ast_core
 *
 * @param ast The AST to copy.
 * @return The newly created copy.
 */
ast_Ast ast_copy (ast_Ast ast);

/**
 * @brief Destroy an AST.
 * @ingroup ast_core
 *
 * @param ast The AST to destroy.
 */
void ast_destroy (ast_Ast ast);

/**
 * @brief Write the representation an AST to `stdout`.
 * @ingroup ast_utilities
 *
 * @param ast The AST to display.
 *
 * @note Output format is implementation-defined and may change.
 */
void ast_display (ast_Ast ast);

/**
 * @brief Format an AST as a string.
 * @ingroup ast_utilities
 *
 * @param ast The AST to format.
 * @return A newly allocated string containing the formatted AST.
 *
 * @warning The returned string must be freed with free().
 */
char *ast_format (ast_Ast ast);

/**
 * @brief Check whether an AST represents a number.
 * @ingroup ast_utilities
 *
 * @param ast The AST to query.
 * @return `true` if the node is a number, `false` otherwise.
 */
bool ast_isNumber (ast_Ast ast);

/**
 * @brief Get the value stored in a number AST.
 * @ingroup ast_utilities
 *
 * @param ast The AST to query.
 * @return The integer value stored in the AST node.
 *
 * @warning Behavior is undefined if the node is not a number.
 * Use ast_isNumber() first to check its type.
 *
 * @see ast_isNumber
 */
int ast_getNumberValue (ast_Ast ast);

#endif
