#include <stdio.h>

#include "rpl/ast.h"

static void displayType (struct ast_type *type);
static void displayExpression (struct ast_expression *expression);
static void displayStatement (struct ast_statement *statement);

static int depth;

static void indent (void)
{
	int i;
	for (i = 0; i < depth; i++) printf("\t");
}

static void displayNameUnqual(struct ast_nameUnqual unqual)
{
	printf("%s", unqual.identifier);
}

static void displayNameRel(struct ast_nameRel rel)
{
	int i;

	for (i = 0; i < rel.namespacec; i++) {
		printf("%s::", rel.namespaces[i]);
	}

	printf("%s", rel.identifier);
}

static void displayNameQual(struct ast_nameQual qual)
{
	int i;

	printf("%s:", qual.package);

	for (i = 0; i < qual.namespacec; i++) {
		printf("%s::", qual.namespaces[i]);
	}

	printf("%s", qual.identifier);
}

static void displayName(struct ast_name *name)
{
	switch (name->type) {
	case ast_nameUnqual: displayNameUnqual(name->as.unqual); break;
	case ast_nameRel: displayNameRel(name->as.rel); break;
	case ast_nameQual: displayNameQual(name->as.qual); break;
	}
}

static void displayTypeStruct (struct ast_typeStruct struct_)
{
	int i;

	printf("struct ");
	displayName(struct_.name);

	printf("<");
	for (i = 0; i < struct_.gparamc; i++) {
		displayType(struct_.gparams[i]);
		if (i < struct_.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayTypeRecord (struct ast_typeRecord record)
{
	int i;

	printf("record ");
	displayName(record.name);

	printf("<");
	for (i = 0; i < record.gparamc; i++) {
		displayType(record.gparams[i]);
		if (i < record.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayTypePointer (struct ast_typePointer pointer)
{
	printf("*");
	displayType(pointer.pointee);
}

static void displayTypeParam (struct ast_typeParam param)
{
	printf("%s", param.identifier);
}

static void displayTypeEnum (struct ast_typeEnum enum_)
{
	printf("enum ");
	displayName(enum_.name);
}

static void displayType (struct ast_type *type)
{
	switch (type->type) {
	case ast_bool: printf("bool"); break;
	case ast_ulong: printf("ulong"); break;
	case ast_typeStruct: displayTypeStruct(type->as.struct_); break;
	case ast_typeRecord: displayTypeRecord(type->as.record); break;
	case ast_typePointer: displayTypePointer(type->as.pointer); break;
	case ast_typeParam: displayTypeParam(type->as.param); break;
	case ast_typeChar: printf("char"); break;
	case ast_typeEnum: displayTypeEnum(type->as.enum_); break;
	case ast_typeUnit: printf("unit"); break;
	}
}

static void displayLocal (struct ast_local *local)
{
	printf("%s ", local->identifier);
	displayType(local->type);
}

static void displayNumber (struct ast_number number)
{
	printf("%d", number.value);
}

static void displayBoolean (struct ast_boolean boolean)
{
	switch (boolean.value) {
	case true: printf("true"); break;
	case false: printf("false"); break;
	}
}

static void displayVar (struct ast_var var)
{
	printf("%s", var.identifier);
}

static void displayGroup (struct ast_group group)
{
	printf("(");
	displayExpression(group.expression);
	printf(")");
}

static void displayCall (struct ast_call call)
{
	int i;

	displayExpression(call.callee);

	printf("(");
	for (i = 0; i < call.argc; i++) {
		displayExpression(call.args[i]);
		if (i < call.argc - 1) printf(", ");
	}
	printf(")");

	printf("<");
	for (i = 0; i < call.gparamc; i++) {
		displayType(call.gparams[i]);
		if (i < call.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayNot (struct ast_not not)
{
	printf("!");
	displayExpression(not.expression);
}

static void displayNegate (struct ast_negate negate)
{
	printf("-");
	displayExpression(negate.expression);
}

static void displayProduct (struct ast_product product)
{
	displayExpression(product.left);
	printf(" * ");
	displayExpression(product.right);
}

static void displaySum (struct ast_sum sum)
{
	displayExpression(sum.left);
	printf(" + ");
	displayExpression(sum.right);
}

static void displayDiff (struct ast_diff diff)
{
	displayExpression(diff.left);
	printf(" - ");
	displayExpression(diff.right);
}

static void displayLess (struct ast_less less)
{
	displayExpression(less.left);
	printf(" < ");
	displayExpression(less.right);
}

static void displayEqual (struct ast_equal equal)
{
	displayExpression(equal.left);
	printf(" == ");
	displayExpression(equal.right);
}

static void displayAnd (struct ast_and and)
{
	displayExpression(and.left);
	printf(" && ");
	displayExpression(and.right);
}

static void displayOr (struct ast_or or)
{
	displayExpression(or.left);
	printf(" || ");
	displayExpression(or.right);
}

static void displayAssign (struct ast_assign assign)
{
	displayExpression(assign.left);
	printf(" = ");
	displayExpression(assign.right);
}

static void displayAccess (struct ast_access access)
{
	displayExpression(access.expression);
	printf(".%s", access.member);
}

static void displayRef (struct ast_ref ref)
{
	printf("&");
	displayExpression(ref.expression);
}

static void displayDeref (struct ast_deref deref)
{
	printf("*");
	displayExpression(deref.expression);
}

static void displayIndex (struct ast_index index)
{
	displayExpression(index.left);
	printf("[");
	displayExpression(index.right);
	printf("]");
}

static void displayCharacter (struct ast_character character)
{
	printf("'");
	switch (character.value) {
	case '\0': printf("\\0"); break;
	case '\n': printf("\\n"); break;
	case '\t': printf("\\t"); break;
	case '\\': printf("\\\\"); break;
	case '\'': printf("\\'"); break;
	default: printf("%c", character.value);
	}
	printf("'");
}

static void displayArray (struct ast_array array)
{
	int i;

	printf("{");
	for (i = 0; i < array.elementc; i++) {
		printf(" ");
		displayExpression(array.elements[i]);
		if (i < array.elementc - 1) printf(",");
	}
	printf(" }<");
	displayType(array.elementType);
	printf(">");
}

static void displayString(struct ast_string string)
{
	char *c;

	printf("\"");
	for (c = string.value; *c != '\0'; c++) {
		switch (*c) {
		case '\n': printf("\\n"); break;
		case '\t': printf("\\t"); break;
		case '\\': printf("\\\\"); break;
		case '"': printf("\\\""); break;
		default: printf("%c", *c);
		}
	}
	printf("\"");
}

static void displayEnum(struct ast_enumerable enumerable)
{
	printf("@");
	displayName(enumerable.enum_);
	printf(".");
	printf("%s", enumerable.member);
}

static void displayExpression (struct ast_expression *expression)
{
	switch (expression->type) {
	case ast_number: displayNumber(expression->as.number); break;
	case ast_boolean: displayBoolean(expression->as.boolean); break;
	case ast_var: displayVar(expression->as.var); break;
	case ast_group: displayGroup(expression->as.group); break;
	case ast_call: displayCall(expression->as.call); break;
	case ast_not: displayNot(expression->as.not); break;
	case ast_negate: displayNegate(expression->as.negate); break;
	case ast_product: displayProduct(expression->as.product); break;
	case ast_sum: displaySum(expression->as.sum); break;
	case ast_diff: displayDiff(expression->as.diff); break;
	case ast_less: displayLess(expression->as.less); break;
	case ast_equal: displayEqual(expression->as.equal); break;
	case ast_and: displayAnd(expression->as.and); break;
	case ast_or: displayOr(expression->as.or); break;
	case ast_assign: displayAssign(expression->as.assign); break;
	case ast_access: displayAccess(expression->as.access); break;
	case ast_ref: displayRef(expression->as.ref); break;
	case ast_deref: displayDeref(expression->as.deref); break;
	case ast_index: displayIndex(expression->as.index); break;
	case ast_character: displayCharacter(expression->as.character); break;
	case ast_array: displayArray(expression->as.array); break;
	case ast_string: displayString(expression->as.string); break;
	case ast_enumerable: displayEnum(expression->as.enumerable); break;
	case ast_unit: printf("#"); break;
	}
}

static void displayExpstm (struct ast_expstm expstm)
{
	displayExpression(expstm.expression);
	printf(";");
}

static void displayReturn (struct ast_return return_)
{
	printf("return ");
	displayExpression(return_.expression);
	printf(";");
}

static void displayBlock (struct ast_block block)
{
	int i;

	printf("{\n");
	depth++;

	for (i = 0; i < block.stmtc; i++) {
		indent();
		displayStatement(block.stmts[i]);
		printf("\n");
	}

	depth--;
	indent();
	printf("}");
}

static void displayWhile (struct ast_while while_)
{
	printf("while (");
	displayExpression(while_.condition);
	printf(") ");
	displayStatement(while_.body);
}

static void displayIf (struct ast_if if_)
{
	printf("if (");
	displayExpression(if_.condition);
	printf(") ");
	displayStatement(if_.ifbody);

	if (if_.elsebody != NULL) {
		printf(" else ");
		displayStatement(if_.elsebody);
	}
}

static void displayStatement (struct ast_statement *statement)
{
	switch (statement->type) {
	case ast_expstm: displayExpstm(statement->as.expstm); break;
	case ast_return: displayReturn(statement->as.return_); break;
	case ast_block: displayBlock(statement->as.block); break;
	case ast_while: displayWhile(statement->as.while_); break;
	case ast_if: displayIf(statement->as.if_); break;
	}
}

static void displayFn (struct ast_fn fn)
{
	int i;

	printf("fn %s", fn.identifier);

	printf("(");
	for (i = 0; i < fn.paramc; i++) {
		displayLocal(fn.params[i]);

		if (i < fn.paramc - 1) printf(", ");
	}
	printf(")");

	printf("<");
	for (i = 0; i < fn.gparamc; i++) {
		printf("%s", fn.gparams[i]);
		if (i < fn.gparamc - 1) printf(", ");
	}
	printf("> ");

	displayType(fn.returnType);

	printf(" {\n");
	for (i = 0; i < fn.localc; i++) {
		printf("\t");
		displayLocal(fn.locals[i]);
		printf("\n");
	}

	printf("} ");

	displayBlock(fn.body);
}

static void displayDeclarationStruct (struct ast_declarationStruct struct_)
{
	int i;

	printf("struct %s<", struct_.identifier);
	for (i = 0; i < struct_.gparamc; i++) {
		printf("%s", struct_.gparams[i]);
		if (i < struct_.gparamc - 1) printf(", ");
	}
	printf("> {\n");
	for (i = 0; i < struct_.memberc; i++) {
		printf("\t");
		displayLocal(struct_.members[i]);
		printf("\n");
	}
	printf("}");
}

static void displayDeclarationRecord (struct ast_declarationRecord record)
{
	int i;

	printf("record %s<", record.identifier);
	for (i = 0; i < record.gparamc; i++) {
		printf("%s", record.gparams[i]);
		if (i < record.gparamc - 1) printf(", ");
	}
	printf("> {\n");
	for (i = 0; i < record.memberc; i++) {
		printf("\t");
		displayLocal(record.members[i]);
		printf("\n");
	}
	printf("}");
}

static void displayDeclarationEnum(struct ast_declarationEnum enum_)
{
	int i;

	printf("enum %s {", enum_.identifier);
	for (i = 0; i < enum_.memberc; i++) {
		printf("\n\t%s", enum_.members[i]);
	}
	printf("\n}");
}

static void displayDeclaration (struct ast_declaration *declaration)
{
	switch (declaration->type) {
	case ast_fn: displayFn(declaration->as.fn); break;
	case ast_declarationStruct:
		displayDeclarationStruct(declaration->as.struct_);
		break;
	case ast_declarationRecord:
		displayDeclarationRecord(declaration->as.record);
		break;
	case ast_declarationEnum:
		displayDeclarationEnum(declaration->as.enum_);
		break;
	}
}

void ast_display (struct ast_ast *ast)
{
	int i;

	depth = 0;

	printf("package %s\n", ast->package);

	printf("namespace ");
	for (i = 0; i < ast->namespacec; i++) {
		printf("%s", ast->namespaces[i]);
		if (i < ast->namespacec - 1) printf("::");
	}
	printf("\n\n");

	printf("import {\n");
	for (i = 0; i < ast->importc; i++) {
		printf("\t%s\n", ast->imports[i]);
	}
	printf("}\n");

	printf("export {\n");
	for (i = 0; i < ast->exportc; i++) {
		printf("\t%s\n", ast->exports[i]);
	}
	printf("}\n");

	for (i = 0; i < ast->declarationc; i++) {
		printf("\n");
		displayDeclaration(ast->declarations[i]);
		printf("\n");
	}
}
