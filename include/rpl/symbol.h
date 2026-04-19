#ifndef rpl_SYMBOL_H
#define rpl_SYMBOL_H

struct symbol_function {
	char *identifier;
};

enum symbol_type {
	symbol_function,
	symbol_struct,
	symbol_record,
	symbol_enum
};

struct symbol_symbol {
	enum symbol_type type;
	union {
		struct symbol_function function;
	} as;
};

void symbol_display(struct symbol_symbol *symbol);

#endif
