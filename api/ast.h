#ifndef AST_API_H
#define AST_API_H

typedef struct ast_ast *ast_Ast;

ast_Ast ast_createNumber (int value);
ast_Ast ast_createSum (ast_Ast left, ast_Ast right);

ast_Ast ast_copy (ast_Ast ast);

void ast_destroy (ast_Ast ast);

void ast_display (ast_Ast ast);

char *ast_format (ast_Ast ast);

bool ast_isNumber (ast_Ast ast);
bool ast_isSum (ast_Ast ast);

int ast_getNumberValue (ast_Ast ast);
ast_Ast ast_getSumLeft (ast_Ast ast);
ast_Ast ast_getSumRight (ast_Ast ast);

#endif
