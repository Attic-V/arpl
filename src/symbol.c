#include <stdio.h>

#include "rpl/symbol.h"

static void displayType(struct symbol_type *type)
{
	printf("%%TYPE%%");
}

static void displayLocal(struct symbol_local *local)
{
	printf("%s ", local->identifier);
	displayType(local->type);
}

static void displayFunction(struct symbol_function function)
{
	int i;

	printf("fn %s", function.identifier);

	printf("(");
	for (i = 0; i < function.paramc; i++) {
		displayLocal(function.paramv[i]);
		if (i < function.paramc - 1) printf(", ");
	}
	printf(")\n");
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
