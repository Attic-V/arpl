/**
 * @file
 * @brief test brief
 *
 * test description
 */

#ifndef AST_API_H
#define AST_API_H

/**
 * @struct ast_ast
 * @brief test brief
 *
 * test description
 */
struct ast_ast;

/**
 * @brief test brief
 *
 * test description
 *
 * @param value test desc
 * @return test ret val
 */
struct ast_ast *ast_createNumber (int value);

struct ast_ast *ast_copy (struct ast_ast *ast);

void ast_destroy (struct ast_ast *ast);
void ast_display (struct ast_ast *ast);
char *ast_format (struct ast_ast *ast);

bool ast_isNumber (struct ast_ast *ast);

int ast_getNumberValue (struct ast_ast *ast);

#endif
