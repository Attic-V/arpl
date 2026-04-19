#include <stdio.h>

#include "rpl/symbol.h"

static void displayFunction(struct symbol_function function)
{
	printf("fn %s\n", function.identifier);
}

void symbol_display(struct symbol_symbol *symbol)
{
	switch (symbol->type) {
	case symbol_function: displayFunction(symbol->as.function); break;
	case symbol_struct: printf("struct\n"); break;
	case symbol_record: printf("record\n"); break;
	case symbol_enum: printf("enum\n"); break;
	}
}
