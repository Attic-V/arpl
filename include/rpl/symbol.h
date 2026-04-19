#ifndef rpl_SYMBOL_H
#define rpl_SYMBOL_H

struct symbol_namespace {
	char **segmentv;
	int segmentc;
};

struct symbol_nameUnqual {
	char *identifier;
};

struct symbol_nameQual {
	struct symbol_namespace *namespace;
	char *identifier;
};

enum symbol_nameType {
	symbol_nameUnqual,
	symbol_nameQual
};

struct symbol_name {
	enum symbol_nameType type;
	struct {
		struct symbol_nameUnqual unqual;
		struct symbol_nameQual qual;
	} as;
};

struct symbol_typeStruct {
	struct symbol_name *name;

	struct symbol_type **gparamv;
	int gparamc;
};

struct symbol_typeRecord {
	struct symbol_name *name;

	struct symbol_type **gparamv;
	int gparamc;
};

struct symbol_typePointer {
	struct symbol_type *pointee;
};

struct symbol_typeParam {
	char *identifier;
};

struct symbol_typeEnum {
	struct symbol_name *name;
};

enum symbol_typeType {
	symbol_typeBool,
	symbol_typeUlong,
	symbol_typeStruct,
	symbol_typeRecord,
	symbol_typePointer,
	symbol_typeParam,
	symbol_typeChar,
	symbol_typeEnum,
	symbol_typeUnit
};

struct symbol_type {
	enum symbol_typeType type;
	union {
		struct symbol_typeStruct struct_;
		struct symbol_typeRecord record_;
		struct symbol_typePointer pointer;
		struct symbol_typeParam param;
		struct symbol_typeEnum enum_;
	} as;
};

struct symbol_local {
	char *identifier;
	struct symbol_type *type;
};

struct symbol_function {
	char *identifier;

	struct symbol_local **paramv;
	int paramc;

	char **gparamv;
	int gparamc;

	struct symbol_type *returnType;

	struct symbol_local **localv;
	int localc;
};

enum symbol_symbolType {
	symbol_function,
	symbol_struct,
	symbol_record,
	symbol_enum
};

struct symbol_symbol {
	enum symbol_symbolType type;
	union {
		struct symbol_function function;
	} as;
};

void symbol_display(struct symbol_symbol *symbol);

#endif
