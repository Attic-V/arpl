#ifndef rpl_AST_H
#define rpl_AST_H

#include <stdbool.h>

struct ast_nameUnqual {
	char *identifier;
};

struct ast_nameRel {
	char **namespaces;
	int namespacec;
	char *identifier;
};

struct ast_nameQual {
	char *package;
	char **namespaces;
	int namespacec;
	char *identifier;
};

enum ast_nameType {
	ast_nameUnqual,
	ast_nameRel,
	ast_nameQual
};

struct ast_name {
	enum ast_nameType type;
	union {
		struct ast_nameUnqual unqual;
		struct ast_nameRel rel;
		struct ast_nameQual qual;
	} as;
};

struct ast_typeStruct {
	struct ast_name *name;

	struct ast_type **gparams;
	int gparamc;
};

struct ast_typeRecord {
	struct ast_name *name;

	struct ast_type **gparams;
	int gparamc;
};

struct ast_typePointer {
	struct ast_type *pointee;
};

struct ast_typeParam {
	char *identifier;
};

struct ast_typeEnum {
	struct ast_name *name;
};

enum ast_typeType {
	ast_bool,
	ast_ulong,
	ast_typeStruct,
	ast_typeRecord,
	ast_typePointer,
	ast_typeParam,
	ast_typeChar,
	ast_typeEnum,
	ast_typeUnit
};

struct ast_type {
	enum ast_typeType type;
	union {
		struct ast_typeStruct struct_;
		struct ast_typeRecord record;
		struct ast_typePointer pointer;
		struct ast_typeParam param;
		struct ast_typeEnum enum_;
	} as;
};

struct ast_local {
	char *identifier;
	struct ast_type *type;
};

struct ast_number {
	int value;
};

struct ast_boolean {
	bool value;
};

struct ast_var {
	char *identifier;
};

struct ast_group {
	struct ast_expression *expression;
};

struct ast_call {
	struct ast_expression *callee;
	struct ast_expression **args;
	int argc;

	struct ast_type **gparams;
	int gparamc;
};

struct ast_not {
	struct ast_expression *expression;
};

struct ast_negate {
	struct ast_expression *expression;
};

struct ast_product {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_sum {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_diff {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_less {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_equal {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_and {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_or {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_assign {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_access {
	struct ast_expression *expression;
	char *member;
};

struct ast_ref {
	struct ast_expression *expression;
};

struct ast_deref {
	struct ast_expression *expression;
};

struct ast_index {
	struct ast_expression *left;
	struct ast_expression *right;
};

struct ast_character {
	char value;
};

struct ast_array {
	struct ast_type *elementType;
	struct ast_expression **elements;
	int elementc;
};

struct ast_string {
	char *value;
};

struct ast_enumerable {
	struct ast_name *enum_;
	char *member;
};

enum ast_expressionType {
	ast_number,
	ast_boolean,
	ast_var,
	ast_group,
	ast_call,
	ast_not,
	ast_negate,
	ast_product,
	ast_sum,
	ast_diff,
	ast_less,
	ast_equal,
	ast_and,
	ast_or,
	ast_assign,
	ast_access,
	ast_ref,
	ast_deref,
	ast_index,
	ast_character,
	ast_array,
	ast_string,
	ast_enumerable,
	ast_unit
};

struct ast_expression {
	enum ast_expressionType type;
	union {
		struct ast_number number;
		struct ast_boolean boolean;
		struct ast_var var;
		struct ast_group group;
		struct ast_call call;
		struct ast_not not;
		struct ast_negate negate;
		struct ast_product product;
		struct ast_sum sum;
		struct ast_diff diff;
		struct ast_less less;
		struct ast_equal equal;
		struct ast_and and;
		struct ast_or or;
		struct ast_assign assign;
		struct ast_access access;
		struct ast_ref ref;
		struct ast_deref deref;
		struct ast_index index;
		struct ast_character character;
		struct ast_array array;
		struct ast_string string;
		struct ast_enumerable enumerable;
	} as;
};

struct ast_expstm {
	struct ast_expression *expression;
};

struct ast_return {
	struct ast_expression *expression;
};

struct ast_block {
	struct ast_statement **stmts;
	int stmtc;
};

struct ast_while {
	struct ast_expression *condition;
	struct ast_statement *body;
};

struct ast_if {
	struct ast_expression *condition;
	struct ast_statement *ifbody, *elsebody;
};

enum ast_statementType {
	ast_expstm,
	ast_return,
	ast_block,
	ast_while,
	ast_if
};

struct ast_statement {
	enum ast_statementType type;
	union {
		struct ast_expstm expstm;
		struct ast_return return_;
		struct ast_block block;
		struct ast_while while_;
		struct ast_if if_;
	} as;
};

struct ast_fn {
	char *identifier;
	struct ast_type *returnType;

	char **gparams;
	struct ast_local **params;
	struct ast_local **locals;

	int gparamc;
	int paramc;
	int localc;

	struct ast_block body;
};

struct ast_declarationStruct {
	char *identifier;
	struct ast_local **members;
	int memberc;
	char **gparams;
	int gparamc;
};

struct ast_declarationRecord {
	char *identifier;
	struct ast_local **members;
	int memberc;
	char **gparams;
	int gparamc;
};

struct ast_declarationEnum {
	char *identifier;
	char **members;
	int memberc;
};

enum ast_declarationType {
	ast_fn,
	ast_declarationStruct,
	ast_declarationRecord,
	ast_declarationEnum
};

struct ast_declaration {
	enum ast_declarationType type;
	union {
		struct ast_fn fn;
		struct ast_declarationStruct struct_;
		struct ast_declarationRecord record;
		struct ast_declarationEnum enum_;
	} as;
};

struct ast_ast {
	char *package;
	char **namespaces;
	int namespacec;

	char **imports;
	char **exports;
	int importc;
	int exportc;

	struct ast_declaration **declarations;
	int declarationc;
};

void ast_display (struct ast_ast *ast);

#endif
