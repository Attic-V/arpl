#ifndef AST_API_H
#define AST_API_H

/**
 * @defgroup ast_api AST API
 * @brief brief
 *
 * description
 */

/**
 * @defgroup ast_types Types
 * @ingroup ast_api
 * @brief brief
 *
 * description
 */

/**
 * @defgroup ast_core Core
 * @ingroup ast_api
 * @brief brief
 *
 * description
 */

/**
 * @defgroup ast_utilities Utilities
 * @ingroup ast_api
 * @brief brief
 *
 * description
 */

/**
 * @brief type
 * @ingroup ast_types
 *
 * the ast type
 */
typedef struct ast_ast ast_ast;
// ^-- change this later. only exists for temporary docs configuration

/**
 * @brief Create an AST object representing a number.
 * @ingroup ast_core
 *
 * @param value The integer value to store in the AST node.
 * @return A pointer to the newly created AST node, or NULL on failure.
 */
struct ast_ast *ast_createNumber (int value);

/**
 * @brief Create a deep copy of an AST.
 * @ingroup ast_core
 *
 * @param ast Pointer to the AST node to copy.
 * @return A pointer to the newly allocated copy, or NULL on failure.
 */
struct ast_ast *ast_copy (struct ast_ast *ast);

/**
 * @brief Destroy an AST and free its memory.
 * @ingroup ast_core
 *
 * @param ast Pointer to the AST node to destroy.
 *
 * @note Safe to call with NULL; the function will do nothing.
 */
void ast_destroy (struct ast_ast *ast);

/**
 * @brief Display an AST to standard output.
 * @ingroup ast_utilities
 *
 * @param ast Pointer to the AST node to display.
 *
 * @note Output format is implementation-defined and may change.
 */
void ast_display (struct ast_ast *ast);

/**
 * @brief Format an AST as a string.
 * @ingroup ast_utilities
 *
 * @param ast Pointer to the AST node to format.
 * @return A newly allocated string containing the formatted AST.
 *
 * @warning The returned string must be freed with free().
 */
char *ast_format (struct ast_ast *ast);

/**
 * @brief Check whether an AST node represents a number.
 * @ingroup ast_utilities
 *
 * @param ast Pointer to the AST node to query.
 * @return true if the node is a number, false otherwise.
 */
bool ast_isNumber (struct ast_ast *ast);

/**
 * @brief Get the numeric value stored in an AST node.
 * @ingroup ast_utilities
 *
 * @param ast Pointer to the AST node to query.
 * @return The integer value stored in the AST node.
 *
 * @warning Behavior is undefined if the node is not a number.
 *          Use ast_isNumber() first to check.
 */
int ast_getNumberValue (struct ast_ast *ast);

#endif
