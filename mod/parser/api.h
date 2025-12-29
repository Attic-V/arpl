#ifndef PARSER_API_H
#define PARSER_API_H

#include "scanner.h"

/**
 * \defgroup parser_api Parser API
 * \brief Turn tokens into CSTs and ASTs.
 */

/**
 * \brief Parser object type.
 * \ingroup parser_api
 */
typedef struct parser_parser *parser_Parser;

/**
 * \brief Create a parser object.
 * \ingroup parser_api
 *
 * \return Parser object.
 */
parser_Parser parser_create (void);

/**
 * \brief Destroy a parser object.
 * \ingroup parser_api
 *
 * \param parser Parser object.
 */
void parser_destroy (parser_Parser parser);

/**
 * \brief Attach a parser to a scanner.
 * \ingroup parser_api
 *
 * \param parser Parser object.
 * \param scanner Scanner object.
 *
 * \note This does not transfer ownership.
 *
 * \see \ref ownership
 */
void parser_attach (parser_Parser parser, struct scanner_scanner *scanner);

/**
 * \brief Detach a parser from a scanner.
 * \ingroup parser_api
 *
 * \param parser Parser object.
 */
void parser_detach (parser_Parser parser);

/**
 * \brief Get an AST from a parser.
 * \ingroup parser_api
 *
 * \param parser Parser
 * \return AST
 *
 * \note The AST must be destroyed with `ast_destroy()`.
 * \important The parser must be attached to a scanner.
 */
struct ast_ast *parser_getAst (parser_Parser parser);

/**
 * \brief Get a CST from a parser.
 * \ingroup parser_api
 *
 * \param parser Parser
 * \return CST
 *
 * \note The CST must be destroyed with `cst_destroy()`.
 * \important The parser must be attached to a scanner.
 */
struct cst_cst *parser_getCst (parser_Parser parser);

#endif
