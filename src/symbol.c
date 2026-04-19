#include <stdio.h>

#include "rpl/symbol.h"

void symbol_display(struct symbol_symbol symbol)
{
	switch (symbol.type) {
	case symbol_function: printf("function\n"); break;
	case symbol_struct: printf("struct\n"); break;
	case symbol_record: printf("record\n"); break;
	case symbol_enum: printf("enum\n"); break;
	}
}
