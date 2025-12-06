#ifndef AST_H
#define AST_H

enum ast_type {
	ast_type_empty,
	ast_type_number,
};

struct ast_ast {
	enum ast_type type;
	union {
		struct {
			int value;
		} number;
	} as;
};

void ast_display (struct ast_ast ast);

#endif

