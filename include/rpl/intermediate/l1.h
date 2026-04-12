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
