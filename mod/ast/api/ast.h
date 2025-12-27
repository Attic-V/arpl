#ifndef AST_H
#define AST_H

struct ast_ast;

struct ast_ast *ast_createDud (void);
struct ast_ast *ast_createNumber (int value);

struct ast_ast *ast_copy (struct ast_ast *ast);

void ast_destroy (struct ast_ast *ast);
void ast_display (struct ast_ast *ast);
char *ast_format (struct ast_ast *ast);

#endif
