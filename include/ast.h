#ifndef AST_H
#define AST_H

enum ast_type {
	ast_type_empty,
	ast_type_number,
	ast_type_unexpected,
};

struct ast_ast {
	enum ast_type type;
	union {
		struct {
			int value;
		} number;
		struct {
			char c;
		} unexpected;
	} as;
};

void ast_display (struct ast_ast ast);

#endif

