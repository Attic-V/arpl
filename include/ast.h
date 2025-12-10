#ifndef AST_H
#define AST_H

enum ast_expressionType {
	ast_expressionType_number,
};

struct ast_expression {
	enum ast_expressionType type;
	union {
		struct {
			int value;
		} number;
	} as;
};

enum ast_otherType {
	ast_otherType_empty,
	ast_otherType_unexpected,
};

struct ast_other {
	enum ast_otherType type;
	union {
		struct {
			char c;
		} unexpected;
	} as;
};

enum ast_type {
	ast_type_expression,
	ast_type_other,
};

struct ast_ast {
	enum ast_type type;
	union {
		struct ast_expression expression;
		struct ast_other other;
	} as;
};

void ast_display (struct ast_ast ast);

#endif

