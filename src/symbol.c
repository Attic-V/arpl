#include <stdio.h>

#include "rpl/symbol.h"

static void displayType(struct symbol_type *type);

static void displayNamespace(struct symbol_namespace *s)
{
	int i;

	for (i = 0; i < s->segmentc; i++) {
		printf("%s", s->segmentv[i]);
		if (i < s->segmentc - 1) printf("::");
	}
}

static void displayNameUnqual(struct symbol_nameUnqual u)
{
	printf("%s", u.identifier);
}

static void displayNameQual(struct symbol_nameQual q)
{
	displayNamespace(q.namespace);
	printf(":%s", q.identifier);
}

static void displayName(struct symbol_name *name)
{
	switch (name->type) {
	case symbol_nameUnqual: displayNameUnqual(name->as.unqual); break;
	case symbol_nameQual: displayNameQual(name->as.qual); break;
	}
}

static void displayTypeStruct(struct symbol_typeStruct struct_)
{
	int i;

	printf("struct ");
	displayName(struct_.name);

	printf("<");
	for (i = 0; i < struct_.gparamc; i++) {
		displayType(struct_.gparamv[i]);
		if (i < struct_.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayTypeRecord(struct symbol_typeRecord record_)
{
	int i;

	printf("record ");
	displayName(record_.name);

	printf("<");
	for (i = 0; i < record_.gparamc; i++) {
		displayType(record_.gparamv[i]);
		if (i < record_.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayTypePointer(struct symbol_typePointer pointer)
{
	printf("*");
	displayType(pointer.pointee);
}

static void displayTypeParam(struct symbol_typeParam param)
{
	printf("%s", param.identifier);
}

static void displayTypeEnum(struct symbol_typeEnum enum_)
{
	printf("enum ");
	displayName(enum_.name);
}

static void displayType(struct symbol_type *type)
{
	switch (type->type) {
	case symbol_typeBool: printf("bool"); break;
	case symbol_typeUlong: printf("ulong"); break;
	case symbol_typeStruct: displayTypeStruct(type->as.struct_); break;
	case symbol_typeRecord: displayTypeRecord(type->as.record_); break;
	case symbol_typePointer: displayTypePointer(type->as.pointer); break;
	case symbol_typeParam: displayTypeParam(type->as.param); break;
	case symbol_typeChar: printf("char"); break;
	case symbol_typeEnum: displayTypeEnum(type->as.enum_); break;
	case symbol_typeUnit: printf("unit"); break;
	}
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
	printf(")");

	printf("<");
	for (i = 0; i < function.gparamc; i++) {
		printf("%s", function.gparamv[i]);
		if (i < function.gparamc - 1) printf(", ");
	}
	printf("> ");

	displayType(function.returnType);
	printf(" {");
	for (i = 0; i < function.localc; i++) {
		printf("\n\t");
		displayLocal(function.localv[i]);
	}
	printf("\n}\n");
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
