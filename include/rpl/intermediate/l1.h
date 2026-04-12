#ifndef rpl_L1_H
#define rpl_L1_H

struct l1_name {
	char *package;
	char **namespaces;
	int namespacec;
	char *identifier;
};

struct l1_typeStruct {
	struct l1_name *name;

	struct l1_type **gparams;
	int gparamc;
};

struct l1_typeRecord {
	struct l1_name *name;

	struct l1_type **gparams;
	int gparamc;
};

struct l1_typeEnum {
	struct l1_name *name;
};

struct l1_typePointer {
	struct l1_type *pointee;
};

struct l1_typeParam {
	char *identifier;
};

enum l1_typeType {
	l1_typeBool,
	l1_typeUlong,
	l1_typeChar,
	l1_typeUnit,
	l1_typeStruct,
	l1_typeRecord,
	l1_typeEnum,
	l1_typePointer,
	l1_typeParam
};

struct l1_type {
	enum l1_typeType type;
	union {
		struct l1_typeStruct struct_;
		struct l1_typeRecord record_;
		struct l1_typeEnum enum_;
		struct l1_typePointer pointer;
		struct l1_typeParam param;
	} as;
};

struct l1_local {
	char *identifier;
	struct l1_type *type;
};

struct l1_exprNumber {
	int value;
};

struct l1_exprBoolean {
	int value;
};

struct l1_exprVar {
	char *identifier;
};

struct l1_exprGroup {
	struct l1_expr *expr;
};

struct l1_exprCall {
	struct l1_expr *callee;

	struct l1_expr **args;
	int argc;

	struct l1_type **gparams;
	int gparamc;
};

struct l1_exprNot {
	struct l1_expr *expr;
};

struct l1_exprNegate {
	struct l1_expr *expr;
};

struct l1_exprProduct {
	struct l1_expr *left, *right;
};

struct l1_exprSum {
	struct l1_expr *left, *right;
};

struct l1_exprDiff {
	struct l1_expr *left, *right;
};

struct l1_exprLess {
	struct l1_expr *left, *right;
};

struct l1_exprEqual {
	struct l1_expr *left, *right;
};

struct l1_exprAnd {
	struct l1_expr *left, *right;
};

struct l1_exprOr {
	struct l1_expr *left, *right;
};

struct l1_exprAssign {
	struct l1_expr *left, *right;
};

struct l1_exprAccess {
	struct l1_expr *expr;
	char *member;
};

struct l1_exprRef {
	struct l1_expr *expr;
};

struct l1_exprDeref {
	struct l1_expr *expr;
};

struct l1_exprIndex {
	struct l1_expr *left, *right;
};

struct l1_exprChar {
	char value;
};

struct l1_exprArray {
	struct l1_type *elementType;

	struct l1_expr **elements;
	int elementc;
};

struct l1_exprString {
	char *value;
};

struct l1_exprEnum {
	struct l1_name *name;
	char *member;
};

enum l1_exprType {
	l1_exprNumber,
	l1_exprBoolean,
	l1_exprVar,
	l1_exprGroup,
	l1_exprCall,
	l1_exprNot,
	l1_exprNegate,
	l1_exprProduct,
	l1_exprSum,
	l1_exprDiff,
	l1_exprLess,
	l1_exprEqual,
	l1_exprAnd,
	l1_exprOr,
	l1_exprAssign,
	l1_exprAccess,
	l1_exprRef,
	l1_exprDeref,
	l1_exprIndex,
	l1_exprChar,
	l1_exprArray,
	l1_exprString,
	l1_exprEnum,
	l1_exprUnit
};

struct l1_expr {
	enum l1_exprType type;
	union {
		struct l1_exprNumber number;
		struct l1_exprBoolean boolean;
		struct l1_exprVar var;
		struct l1_exprGroup group;
		struct l1_exprCall call;
		struct l1_exprNot not;
		struct l1_exprNegate negate;
		struct l1_exprProduct product;
		struct l1_exprSum sum;
		struct l1_exprDiff diff;
		struct l1_exprLess less;
		struct l1_exprEqual equal;
		struct l1_exprAnd and;
		struct l1_exprOr or;
		struct l1_exprAssign assign;
		struct l1_exprAccess access;
		struct l1_exprRef ref;
		struct l1_exprDeref deref;
		struct l1_exprIndex index;
		struct l1_exprChar char_;
		struct l1_exprArray array;
		struct l1_exprString string;
		struct l1_exprEnum enum_;
	} as;
};

struct l1_stmtIf {
	struct l1_expr *condition;
	struct l1_stmt *thenbody, *elsebody;
};

struct l1_stmtWhile {
	struct l1_expr *condition;
	struct l1_stmt *body;
};

struct l1_stmtReturn {
	struct l1_expr *expr;
};

struct l1_stmtExpr {
	struct l1_expr *expr;
};

struct l1_stmtBlock {
	struct l1_stmt **stmts;
	int stmtc;
};

enum l1_stmtType {
	l1_stmtIf,
	l1_stmtWhile,
	l1_stmtReturn,
	l1_stmtExpr,
	l1_stmtBlock
};

struct l1_stmt {
	enum l1_stmtType type;
	union {
		struct l1_stmtIf if_;
		struct l1_stmtWhile while_;
		struct l1_stmtReturn return_;
		struct l1_stmtExpr expstm;
		struct l1_stmtBlock block;
	} as;
};

struct l1_declFn {
	struct l1_name *name;
	struct l1_type *returnType;

	char **gparams;
	int gparamc;

	struct l1_local **params;
	int paramc;

	struct l1_local **locals;
	int localc;

	struct l1_stmtBlock body;
};

struct l1_declStruct {
	struct l1_name *name;

	char **gparams;
	int gparamc;

	struct l1_local **members;
	int memberc;
};

struct l1_declRecord {
	struct l1_name *name;

	char **gparams;
	int gparamc;

	struct l1_local **members;
	int memberc;
};

struct l1_declEnum {
	struct l1_name *name;

	char **members;
	int memberc;
};

enum l1_declType {
	l1_declFn,
	l1_declStruct,
	l1_declRecord,
	l1_declEnum
};

struct l1_decl {
	enum l1_declType type;
	union {
		struct l1_declFn fn;
		struct l1_declStruct struct_;
		struct l1_declRecord record_;
		struct l1_declEnum enum_;
	} as;
};

struct l1_root {
	struct l1_decl **declarations;
	int declarationc;
};

void l1_display(struct l1_root *l1);

#endif
