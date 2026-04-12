#include <stdio.h>

#include "rpl/intermediate/l1.h"

static void displayType(struct l1_type *type);
static void displayExpr(struct l1_expr *expr);
static void displayStmt(struct l1_stmt *stmt);

static int depth;

static void indent(void)
{
	int i;
	for (i = 0; i < depth; i++) printf("\t");
}

static void displayName(struct l1_name *n)
{
	int i;

	printf("%s:", n->package);

	for (i = 0; i < n->namespacec; i++) {
		printf("%s::", n->namespaces[i]);
	}

	printf("%s", n->identifier);
}

static void displayTypeStruct(struct l1_typeStruct struct_)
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

static void displayTypeRecord(struct l1_typeRecord record_)
{
	int i;

	printf("record ");
	displayName(record_.name);

	printf("<");
	for (i = 0; i < record_.gparamc; i++) {
		displayType(record_.gparams[i]);
		if (i < record_.gparamc - 1) printf(", ");
	}
	printf(">");
}

static void displayTypeEnum(struct l1_typeEnum enum_)
{
	printf("enum ");
	displayName(enum_.name);
}

static void displayTypePointer(struct l1_typePointer pointer)
{
	printf("*");
	displayType(pointer.pointee);
}

static void displayTypeParam(struct l1_typeParam param)
{
	printf("%s", param.identifier);
}

static void displayType(struct l1_type *type)
{
	switch (type->type) {
	case l1_typeBool: printf("bool"); break;
	case l1_typeUlong: printf("ulong"); break;
	case l1_typeChar: printf("char"); break;
	case l1_typeUnit: printf("unit"); break;
	case l1_typeStruct: displayTypeStruct(type->as.struct_); break;
	case l1_typeRecord: displayTypeRecord(type->as.record_); break;
	case l1_typeEnum: displayTypeEnum(type->as.enum_); break;
	case l1_typePointer: displayTypePointer(type->as.pointer); break;
	case l1_typeParam: displayTypeParam(type->as.param); break;
	}
}

static void displayLocal(struct l1_local *local)
{
	printf("%s ", local->identifier);
	displayType(local->type);
}

static void displayExprNumber(struct l1_exprNumber number)
{
	printf("%d", number.value);
}

static void displayExprBoolean(struct l1_exprBoolean boolean)
{
	printf("%s", boolean.value ? "true" : "false");
}

static void displayExprVar(struct l1_exprVar var)
{
	printf("%s", var.identifier);
}

static void displayExprGroup(struct l1_exprGroup group)
{
	printf("(");
	displayExpr(group.expr);
	printf(")");
}

static void displayExprCall(struct l1_exprCall call)
{
	int i;

	displayExpr(call.callee);

	printf("(");
	for (i = 0; i < call.argc; i++) {
		displayExpr(call.args[i]);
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

static void displayExprNot(struct l1_exprNot not)
{
	printf("!");
	displayExpr(not.expr);
}

static void displayExprNegate(struct l1_exprNegate negate)
{
	printf("-");
	displayExpr(negate.expr);
}

static void displayExprProduct(struct l1_exprProduct product)
{
	displayExpr(product.left);
	printf(" * ");
	displayExpr(product.right);
}

static void displayExprSum(struct l1_exprSum sum)
{
	displayExpr(sum.left);
	printf(" + ");
	displayExpr(sum.right);
}

static void displayExprDiff(struct l1_exprDiff diff)
{
	displayExpr(diff.left);
	printf(" - ");
	displayExpr(diff.right);
}

static void displayExprLess(struct l1_exprLess less)
{
	displayExpr(less.left);
	printf(" < ");
	displayExpr(less.right);
}

static void displayExprEqual(struct l1_exprEqual equal)
{
	displayExpr(equal.left);
	printf(" == ");
	displayExpr(equal.right);
}

static void displayExprAnd(struct l1_exprAnd and)
{
	displayExpr(and.left);
	printf(" && ");
	displayExpr(and.right);
}

static void displayExprOr(struct l1_exprOr or)
{
	displayExpr(or.left);
	printf(" || ");
	displayExpr(or.right);
}

static void displayExprAssign(struct l1_exprAssign assign)
{
	displayExpr(assign.left);
	printf(" = ");
	displayExpr(assign.right);
}

static void displayExprAccess(struct l1_exprAccess access)
{
	displayExpr(access.expr);
	printf(".%s", access.member);
}

static void displayExprRef(struct l1_exprRef ref)
{
	printf("&");
	displayExpr(ref.expr);
}

static void displayExprDeref(struct l1_exprDeref deref)
{
	printf("*");
	displayExpr(deref.expr);
}

static void displayExprIndex(struct l1_exprIndex index)
{
	displayExpr(index.left);
	printf("[");
	displayExpr(index.right);
	printf("]");
}

static void displayExprChar(struct l1_exprChar char_)
{
	printf("'");
	switch (char_.value) {
	case '\0': printf("\\0"); break;
	case '\n': printf("\\n"); break;
	case '\t': printf("\\t"); break;
	case '\\': printf("\\\\"); break;
	case '\'': printf("\\'"); break;
	default: printf("%c", char_.value);
	}
	printf("'");
}

static void displayExprArray(struct l1_exprArray array)
{
	int i;

	printf("{");
	for (i = 0; i < array.elementc; i++) {
		printf(" ");
		displayExpr(array.elements[i]);
		if (i < array.elementc - 1) printf(",");
	}
	printf(" }<");
	displayType(array.elementType);
	printf(">");
}

static void displayExprString(struct l1_exprString string)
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

static void displayExprEnum(struct l1_exprEnum enum_)
{
	printf("@");
	displayName(enum_.name);
	printf(".");
	printf("%s", enum_.member);
}

static void displayExpr(struct l1_expr *expr)
{
	switch (expr->type) {
	case l1_exprNumber: displayExprNumber(expr->as.number); break;
	case l1_exprBoolean: displayExprBoolean(expr->as.boolean); break;
	case l1_exprVar: displayExprVar(expr->as.var); break;
	case l1_exprGroup: displayExprGroup(expr->as.group); break;
	case l1_exprCall: displayExprCall(expr->as.call); break;
	case l1_exprNot: displayExprNot(expr->as.not); break;
	case l1_exprNegate: displayExprNegate(expr->as.negate); break;
	case l1_exprProduct: displayExprProduct(expr->as.product); break;
	case l1_exprSum: displayExprSum(expr->as.sum); break;
	case l1_exprDiff: displayExprDiff(expr->as.diff); break;
	case l1_exprLess: displayExprLess(expr->as.less); break;
	case l1_exprEqual: displayExprEqual(expr->as.equal); break;
	case l1_exprAnd: displayExprAnd(expr->as.and); break;
	case l1_exprOr: displayExprOr(expr->as.or); break;
	case l1_exprAssign: displayExprAssign(expr->as.assign); break;
	case l1_exprAccess: displayExprAccess(expr->as.access); break;
	case l1_exprRef: displayExprRef(expr->as.ref); break;
	case l1_exprDeref: displayExprDeref(expr->as.deref); break;
	case l1_exprIndex: displayExprIndex(expr->as.index); break;
	case l1_exprChar: displayExprChar(expr->as.char_); break;
	case l1_exprArray: displayExprArray(expr->as.array); break;
	case l1_exprString: displayExprString(expr->as.string); break;
	case l1_exprEnum: displayExprEnum(expr->as.enum_); break;
	case l1_exprUnit: printf("#"); break;
	}
}

static void displayStmtBlock(struct l1_stmtBlock block)
{
	int i;

	printf("{\n");
	depth++;

	for (i = 0; i < block.stmtc; i++) {
		indent();
		displayStmt(block.stmts[i]);
		printf("\n");
	}

	depth--;
	indent();
	printf("}");
}

static void displayStmtIf(struct l1_stmtIf if_)
{
	printf("if (");
	displayExpr(if_.condition);
	printf(") ");
	displayStmt(if_.thenbody);

	if (if_.elsebody != NULL) {
		printf(" else ");
		displayStmt(if_.elsebody);
	}
}

static void displayStmtWhile(struct l1_stmtWhile while_)
{
	printf("while (");
	displayExpr(while_.condition);
	printf(") ");
	displayStmt(while_.body);
}

static void displayStmtReturn(struct l1_stmtReturn return_)
{
	printf("return ");
	displayExpr(return_.expr);
	printf(";");
}

static void displayStmtExpr(struct l1_stmtExpr expstm)
{
	displayExpr(expstm.expr);
	printf(";");
}

static void displayStmt(struct l1_stmt *stmt)
{
	switch (stmt->type) {
	case l1_stmtIf: displayStmtIf(stmt->as.if_); break;
	case l1_stmtWhile: displayStmtWhile(stmt->as.while_); break;
	case l1_stmtReturn: displayStmtReturn(stmt->as.return_); break;
	case l1_stmtExpr: displayStmtExpr(stmt->as.expstm); break;
	case l1_stmtBlock: displayStmtBlock(stmt->as.block); break;
	}
}

static void displayDeclFn(struct l1_declFn fn)
{
	int i;

	printf("fn ");
	displayName(fn.name);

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

	printf(" {");
	for (i = 0; i < fn.localc; i++) {
		printf("\n\t");
		displayLocal(fn.locals[i]);
	}
	printf("\n} ");

	displayStmtBlock(fn.body);
}

static void displayDeclStruct(struct l1_declStruct struct_)
{
	int i;

	printf("struct ");
	displayName(struct_.name);

	printf("<");
	for (i = 0; i < struct_.gparamc; i++) {
		printf("%s", struct_.gparams[i]);
		if (i < struct_.gparamc - 1) printf(", ");
	}
	printf("> {");
	for (i = 0; i < struct_.memberc; i++) {
		printf("\n\t");
		displayLocal(struct_.members[i]);
	}
	printf("\n}");
}

static void displayDeclRecord(struct l1_declRecord record_)
{
	int i;

	printf("record ");
	displayName(record_.name);

	printf("<");
	for (i = 0; i < record_.gparamc; i++) {
		printf("%s", record_.gparams[i]);
		if (i < record_.gparamc - 1) printf(", ");
	}
	printf(">");

	printf(" ");

	printf("{");
	for (i = 0; i < record_.memberc; i++) {
		printf("\n\t");
		displayLocal(record_.members[i]);
	}
	printf("\n}");
}

static void displayDeclEnum(struct l1_declEnum enum_)
{
	int i;

	printf("enum ");
	displayName(enum_.name);
	printf(" {\n");
	for (i = 0; i < enum_.memberc; i++) {
		printf("\t%s\n", enum_.members[i]);
	}
	printf("}");
}

static void displayDecl(struct l1_decl *d)
{
	switch (d->type) {
	case l1_declFn: displayDeclFn(d->as.fn); break;
	case l1_declStruct: displayDeclStruct(d->as.struct_); break;
	case l1_declRecord: displayDeclRecord(d->as.record_); break;
	case l1_declEnum: displayDeclEnum(d->as.enum_); break;
	}
}

void l1_display(struct l1_root *l1)
{
	int i;
	depth = 0;

	for (i = 0; i < l1->declarationc; i++) {
		displayDecl(l1->declarations[i]);

		printf("\n");
		if (i < l1->declarationc - 1) printf("\n");
	}
}
