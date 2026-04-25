#include <stdio.h>
#include <stdlib.h>

#include "rpl/symbol_table.h"

SymbolTable symbolTable_create(void)
{
	return malloc(1);
}

void symbolTable_destroy(SymbolTable table)
{
	free(table);
}

void symbolTable_display(SymbolTable table)
{
	puts("symbol table");
}
