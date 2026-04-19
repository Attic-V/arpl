#ifndef rpl_SYMBOL_H
#define rpl_SYMBOL_H

struct symbol_type {
	char _;
};

struct symbol_local {
	char *identifier;
	struct symbol_type *type;
};

struct symbol_function {
	char *identifier;

	struct symbol_local **paramv;
	int paramc;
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
