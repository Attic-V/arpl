#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/parser.h"

static struct ast_expression *getExpression (void);
static struct ast_statement *getStatement (void);

static Arena arena;
static struct token_token *current;

static struct ast_expression *createExpression (enum ast_expressionType type)
{
	struct ast_expression *e = arena_allocate(arena, sizeof(*e));
	e->type = type;
	return e;
}

static struct ast_statement *createStatement (enum ast_statementType type)
{
	struct ast_statement *s = arena_allocate(arena, sizeof(*s));
	s->type = type;
	return s;
}

static struct ast_declaration *createDeclaration (enum ast_declarationType type)
{
	struct ast_declaration *d = arena_allocate(arena, sizeof(*d));
	d->type = type;
	return d;
}

static struct ast_type *createType (enum ast_typeType type)
{
	struct ast_type *t = arena_allocate(arena, sizeof(*t));
	t->type = type;
	return t;
}

static struct ast_local *createLocal (void)
{
	struct ast_local *l = arena_allocate(arena, sizeof(*l));
	return l;
}

static void expect (char *expected)
{
	fprintf(stderr, "%d: expected %s, ", current->line, expected);

	if (current->type == token_eof) {
		fprintf(stderr, "encountered end of file\n");
	} else {
		fprintf(
			stderr, "encountered '%.*s'\n",
			current->length, current->lexeme
		);
	}
}

static bool match (enum token_type type)
{
	if (current->type == type) {
		current++;
		return true;
	}

	return false;
}

static bool check (enum token_type type)
{
	return current->type == type;
}

static struct token_token consume (enum token_type type, char *expected)
{
	if (current->type == type) return *current++;

	expect(expected);
	exit(1);
}

static int parseIntFromToken (struct token_token token)
{
	int value = 0;

	for (int i = 0; i < token.length; i++) {
		value *= 10;
		value += token.lexeme[i] - '0';
	}

	return value;
}

static char *parseStringFromToken (struct token_token token)
{
	char *buf = arena_allocate(arena, token.length + 1);
	memcpy(buf, token.lexeme, token.length);
	buf[token.length] = '\0';
	return buf;
}

static struct ast_type *getTypeBool (void)
{
	consume(token_bool, "'bool'");
	return createType(ast_bool);
}

static struct ast_type *getTypeUlong (void)
{
	consume(token_ulong, "'ulong'");
	return createType(ast_ulong);
}

static struct ast_type *getTypeStruct (void)
{
	consume(token_struct, "'struct'");
	struct ast_type *type = createType(ast_typeStruct);
	type->as.struct_.identifier =
		parseStringFromToken(consume(token_identifier, "'identifier'"));
	return type;
}

static struct ast_type *getType (void)
{
	switch (current->type) {
	case token_bool: return getTypeBool();
	case token_ulong: return getTypeUlong();
	case token_struct: return getTypeStruct();
	default:
		expect("type");
		exit(1);
	}
}

static struct ast_local *getLocal (void)
{
	struct ast_local *local;

	struct token_token identifierToken;

	char *identifier;
	struct ast_type *type;

	identifierToken = consume(token_identifier, "identifier");
	identifier = parseStringFromToken(identifierToken);
	type = getType();

	local = createLocal();
	local->identifier = identifier;
	local->type = type;
	return local;
}

static struct ast_expression *getNumber (void)
{
	struct token_token token = consume(token_number, "number");

	struct ast_expression *expression = createExpression(ast_number);
	expression->as.number.value = parseIntFromToken(token);
	return expression;
}

static struct ast_expression *getBoolean (void)
{
	struct ast_expression *expression;

	if (match(token_true)) {
		expression = createExpression(ast_boolean);
		expression->as.boolean.value = true;
		return expression;
	}
	if (match(token_false)) {
		expression = createExpression(ast_boolean);
		expression->as.boolean.value = false;
		return expression;
	}

	expect("'true' or 'false'");
	exit(1);
}

static struct ast_expression *getVar (void)
{
	struct token_token token = consume(token_identifier, "identifier");

	struct ast_expression *expression = createExpression(ast_var);
	expression->as.var.identifier = parseStringFromToken(token);
	return expression;
}

static struct ast_expression *getGroup (void)
{
	consume(token_lparen, "'('");
	struct ast_expression *expression = getExpression();
	consume(token_rparen, "')'");

	struct ast_expression *group = createExpression(ast_group);
	group->as.group.expression = expression;
	return group;
}

static struct ast_expression *getPrimary (void)
{
	switch (current->type) {
	case token_number: return getNumber();
	case token_true: return getBoolean();
	case token_false: return getBoolean();
	case token_identifier: return getVar();
	case token_lparen: return getGroup();
	default:
		expect("expression");
		exit(1);
	}
}

static struct ast_expression *getCallOrAccess (void)
{
	struct ast_expression *expression = getPrimary();

	while (check(token_lparen) || check(token_dot)) {
		if (match(token_lparen)) {
			int count = 0;
			int capacity = 1;
			struct ast_expression **arguments =
				malloc(sizeof(*arguments) * capacity);

			if (!check(token_rparen)) {
				do {
					if (count == capacity) {
						capacity *= 2;
						arguments = realloc(arguments,
							sizeof(*arguments) *
							capacity);
					}

					arguments[count++] = getExpression();
				} while (match(token_comma));
			}
			consume(token_rparen, "')'");

			struct ast_expression **args =
				arena_allocate(arena, sizeof(*args) * count);
			memcpy(args, arguments, sizeof(*args) * count);
			free(arguments);

			struct ast_expression *call =
				createExpression(ast_call);
			call->as.call.callee = expression;
			call->as.call.args = args;
			call->as.call.argc = count;
			expression = call;
		}
		if (match(token_dot)) {
			struct ast_expression *access =
				createExpression(ast_access);
			access->as.access.member =
				parseStringFromToken(
					consume(token_identifier, "identifier")
				);
			access->as.access.expression = expression;
			expression = access;
		}
	}

	return expression;
}

static struct ast_expression *getUnary (void)
{
	if (match(token_bang)) {
		struct ast_expression *expression = getUnary();
		struct ast_expression *not = createExpression(ast_not);
		not->as.not.expression = expression;
		return not;
	}
	if (match(token_minus)) {
		struct ast_expression *expression = getUnary();
		struct ast_expression *negate = createExpression(ast_negate);
		negate->as.negate.expression = expression;
		return negate;
	}
	return getCallOrAccess();
}

static struct ast_expression *getProduct (void)
{
	struct ast_expression *expression = getUnary();

	while (match(token_star)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getUnary();

		expression = createExpression(ast_product);
		expression->as.product.left = left;
		expression->as.product.right = right;
	}

	return expression;
}

static struct ast_expression *getSumOrDiff (void)
{
	struct ast_expression *expression = getProduct();

	for (;;) {
		if (match(token_plus)) {
			struct ast_expression *left = expression;
			struct ast_expression *right = getProduct();

			expression = createExpression(ast_sum);
			expression->as.sum.left = left;
			expression->as.sum.right = right;
			continue;
		}
		if (match(token_minus)) {
			struct ast_expression *left = expression;
			struct ast_expression *right = getProduct();

			expression = createExpression(ast_diff);
			expression->as.diff.left = left;
			expression->as.diff.right = right;
			continue;
		}
		break;
	}

	return expression;
}

static struct ast_expression *getRelation (void)
{
	struct ast_expression *expression = getSumOrDiff();

	while (match(token_less)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getSumOrDiff();

		expression = createExpression(ast_less);
		expression->as.less.left = left;
		expression->as.less.right = right;
	}

	return expression;
}

static struct ast_expression *getEquality (void)
{
	struct ast_expression *expression = getRelation();

	while (match(token_equalEqual)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getRelation();

		expression = createExpression(ast_equal);
		expression->as.less.left = left;
		expression->as.less.right = right;
	}

	return expression;
}

static struct ast_expression *getAnd (void)
{
	struct ast_expression *expression = getEquality();

	while (match(token_andAnd)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getEquality();

		expression = createExpression(ast_and);
		expression->as.less.left = left;
		expression->as.less.right = right;
	}

	return expression;
}

static struct ast_expression *getOr (void)
{
	struct ast_expression *expression = getAnd();

	while (match(token_pipePipe)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getAnd();

		expression = createExpression(ast_or);
		expression->as.less.left = left;
		expression->as.less.right = right;
	}

	return expression;
}

static struct ast_expression *getAssign (void)
{
	struct ast_expression *expression = getOr();

	while (match(token_equal)) {
		struct ast_expression *left = expression;
		struct ast_expression *right = getExpression();

		expression = createExpression(ast_assign);
		expression->as.assign.left = left;
		expression->as.assign.right = right;
	}

	return expression;
}

static struct ast_expression *getExpression (void)
{
	return getAssign();
}

static struct ast_statement *getExpstm (void)
{
	struct ast_statement *statement = createStatement(ast_expstm);
	statement->as.expstm.expression = getExpression();
	consume(token_semicolon, "';'");
	return statement;
}

static struct ast_statement *getReturn (void)
{
	consume(token_return, "'return'");
	struct ast_expression *expression = getExpression();
	consume(token_semicolon, "';'");

	struct ast_statement *statement = createStatement(ast_return);
	statement->as.return_.expression = expression;
	return statement;
}

static struct ast_statement *getBlock (void)
{
	int count = 0;
	int cap;
	struct ast_statement **stmts = malloc(sizeof(*stmts) * (cap = 1));

	consume(token_lbrace, "'{'");
	while (!match(token_rbrace)) {
		if (count == cap) {
			stmts = realloc(stmts, sizeof(*stmts) * (cap *= 2));
		}

		stmts[count++] = getStatement();
	}

	struct ast_statement **ss = arena_allocate(arena, sizeof(*ss) * count);
	memcpy(ss, stmts, sizeof(*ss) * count);
	free(stmts);

	struct ast_statement *block = createStatement(ast_block);
	block->as.block.stmts = ss;
	block->as.block.stmtc = count;
	return block;
}

static struct ast_statement *getWhile (void)
{
	consume(token_while, "'while'");
	consume(token_lparen, "'('");
	struct ast_expression *condition = getExpression();
	consume(token_rparen, "')'");
	struct ast_statement *body = getStatement();

	struct ast_statement *statement = createStatement(ast_while);
	statement->as.while_.condition = condition;
	statement->as.while_.body = body;
	return statement;
}

static struct ast_statement *getIf (void)
{
	struct ast_statement *statement;
	struct ast_statement *ifbody, *elsebody;
	struct ast_expression *condition;

	consume(token_if, "'if'");
	consume(token_lparen, "'('");
	condition = getExpression();
	consume(token_rparen, "')'");
	ifbody = getStatement();
	elsebody = match(token_else) ? getStatement() : NULL;

	statement = createStatement(ast_if);
	statement->as.if_.condition = condition;
	statement->as.if_.ifbody = ifbody;
	statement->as.if_.elsebody = elsebody;
	return statement;
}

static struct ast_statement *getStatement (void)
{
	switch (current->type) {
	case token_lbrace: return getBlock();
	case token_if: return getIf();
	case token_return: return getReturn();
	case token_while: return getWhile();
	default: return getExpstm();
	}
}

static struct ast_declaration *getFunction (void)
{
	struct ast_declaration *declaration;

	struct token_token identifierToken;
	char *identifier;
	struct ast_type *returnType;
	struct ast_block body;

	int paramCount = 0;
	int paramCap;
	struct ast_local **params = malloc(sizeof(*params) * (paramCap = 1));

	int localCount = 0;
	int localCap;
	struct ast_local **locals = malloc(sizeof(*locals) * (localCap = 1));

	consume(token_fn, "'fn'");
	identifierToken = consume(token_identifier, "identifier");
	identifier = parseStringFromToken(identifierToken);

	consume(token_lparen, "'('");
	if (!check(token_rparen)) {
		do {
			if (paramCount == paramCap) {
				params = realloc(params,
					sizeof(*params) * (paramCap *= 2)
				);
			}

			params[paramCount++] = getLocal();
		} while (match(token_comma));
	}
	consume(token_rparen, "')'");

	returnType = getType();

	consume(token_lbrace, "'{'");
	while (!match(token_rbrace)) {
		if (localCount == localCap) {
			localCap *= 2;
			locals = realloc(locals, sizeof(*locals) * localCap);
		}

		locals[localCount++] = getLocal();
	}

	body = getBlock()->as.block;

	declaration = createDeclaration(ast_fn);

	declaration->as.fn.identifier = identifier;
	declaration->as.fn.returnType = returnType;
	declaration->as.fn.body = body;

	declaration->as.fn.paramc = paramCount;
	declaration->as.fn.localc = localCount;

	declaration->as.fn.params =
		arena_allocate(arena, sizeof(*params) * paramCount);
	declaration->as.fn.locals =
		arena_allocate(arena, sizeof(*locals) * localCount);

	memcpy(declaration->as.fn.params, params, sizeof(*params) * paramCount);
	memcpy(declaration->as.fn.locals, locals, sizeof(*locals) * localCount);

	free(params);
	free(locals);

	return declaration;
}

static struct ast_declaration *getDeclarationStruct (void)
{
	consume(token_struct, "'struct'");
	char *identifier =
		parseStringFromToken(consume(token_identifier, "identifier"));

	int memCount = 0;
	int memCap;
	struct ast_local **mems = malloc(sizeof(*mems) * (memCap = 1));

	consume(token_lbrace, "'{'");
	while (!match(token_rbrace)) {
		if (memCount == memCap) {
			mems = realloc(mems, sizeof(*mems) * (memCap *= 2));
		}

		mems[memCount++] = getLocal();
	}

	struct ast_declaration *declaration =
		createDeclaration(ast_declarationStruct);
	declaration->as.struct_.identifier = identifier;
	declaration->as.struct_.memberc = memCount;
	declaration->as.struct_.members =
		arena_allocate(arena, sizeof(*mems) * memCount);
	memcpy(declaration->as.struct_.members, mems, sizeof(*mems) * memCount);
	free(mems);
	return declaration;
}

static struct ast_declaration *getDeclaration (void)
{
	switch (current->type) {
	case token_fn: return getFunction();
	case token_struct: return getDeclarationStruct();
	default:
		expect("declaration");
		exit(1);
	}
}

struct ast_ast *parser_parse (struct token_token *tokens, Arena astArena)
{
	arena = astArena;
	current = tokens;

	int dsCount = 0;
	int dsCap;
	struct ast_declaration **ds = malloc(sizeof(*ds) * (dsCap = 1));

	while (!match(token_eof)) {
		if (dsCount == dsCap) {
			ds = realloc(ds, sizeof(*ds) * (dsCap *= 2));
		}

		ds[dsCount++] = getDeclaration();
	}

	struct ast_ast *ast = arena_allocate(arena, sizeof(*ast));
	ast->declarations = arena_allocate(arena, sizeof(*ds) * dsCount);
	memcpy(ast->declarations, ds, sizeof(*ds) * dsCount);
	free(ds);
	ast->declarationc = dsCount;

	return ast;
}
