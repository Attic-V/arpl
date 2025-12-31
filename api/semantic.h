#ifndef SEMANTIC_API_H
#define SEMANTIC_API_H

#include "ast.h"

/**
 * \defgroup semantic_api Semantic API
 * \brief Semantic Analysis
 */

/**
 * \brief Perform semantic analysis on an AST.
 * \ingroup semantic_api
 *
 * \param ast Ast
 */
void semantic_analyze (ast_Ast ast);

#endif
