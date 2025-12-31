#ifndef AST_API_H
#define AST_API_H

typedef struct ast_ast *ast_Ast;

ast_Ast ast_createNumber (int value);

ast_Ast ast_copy (ast_Ast ast);

void ast_destroy (ast_Ast ast);

void ast_display (ast_Ast ast);

char *ast_format (ast_Ast ast);

bool ast_isNumber (ast_Ast ast);

int ast_getNumberValue (ast_Ast ast);

#endif
