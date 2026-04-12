#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpl/parser.h"
#include "rpl/vector_builder.h"

static struct ast_type *getType (void);
static struct ast_expression *getExpression (void);
static struct ast_statement *getStatement (void);
static void *getType_void(void);
static void *getExpression_void (void);
static void* getStatement_void (void);

static Arena arena;
static struct token_token *current;

static struct ast_name *createName(enum ast_nameType type)
{
	struct ast_name *n = arena_allocate(arena, sizeof(*n));
	n->type = type;
	return n;
}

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

static bool peek (enum token_type type)
{
	return current[1].type == type;
}

static struct token_token consume (enum token_type type)
{
	if (current->type == type) return *current++;

	switch (type) {
	case token_and: expect("'&'"); break;
	case token_andAnd: expect("'&&'"); break;
	case token_asperand: expect("'@'"); break;
	case token_bang: expect("'!'"); break;
	case token_bool: expect("'bool'"); break;
	case token_char: expect("'char'"); break;
	case token_character: expect("character"); break;
	case token_colon: expect("':'"); break;
	case token_colonColon: expect("'::'"); break;
	case token_comma: expect("','"); break;
	case token_dot: expect("'.'"); break;
	case token_else: expect("'else'"); break;
	case token_enum: expect("'enum'"); break;
	case token_eof: expect("end of file"); break;
	case token_equal: expect("'='"); break;
	case token_equalEqual: expect("'=='"); break;
	case token_export: expect("'export'"); break;
	case token_false: expect("'false'"); break;
	case token_fn: expect("'fn'"); break;
	case token_greater: expect("'>'"); break;
	case token_hash: expect("'#'"); break;
	case token_identifier: expect("identifier"); break;
	case token_if: expect("'if'"); break;
	case token_import: expect("'import'"); break;
	case token_lbrace: expect("'{'"); break;
	case token_lbracket: expect("'['"); break;
	case token_less: expect("'<'"); break;
	case token_lparen: expect("'('"); break;
	case token_minus: expect("'-'"); break;
	case token_namespace: expect("'namespace'"); break;
	case token_number: expect("number"); break;
	case token_package: expect("'package'"); break;
	case token_pipePipe: expect("'||'"); break;
	case token_plus: expect("'+'"); break;
	case token_rbrace: expect("'}'"); break;
	case token_rbracket: expect("']'"); break;
	case token_record: expect("'record'"); break;
	case token_return: expect("'return'"); break;
	case token_rparen: expect("')'"); break;
	case token_semicolon: expect("';'"); break;
	case token_star: expect("'*'"); break;
	case token_string: expect("string"); break;
	case token_struct: expect("'struct'"); break;
	case token_true: expect("'true'"); break;
	case token_ulong: expect("'ulong'"); break;
	case token_unit: expect("'unit'"); break;
	case token_while: expect("'while'"); break;
	}

	exit(1);
}

static void **manyBefore(enum token_type type, void *(*get)(void), int *count)
{
	void **s;

	VectorBuilder builder = vectorBuilder_create();

	while (!check(type)) {
		vectorBuilder_append(builder, get());
	}

	s = vectorBuilder_freeze(builder, arena, count);
	vectorBuilder_destroy(builder);

	return s;
}

static void **manyUntil(enum token_type type, void *(*get)(void), int *count)
{
	void **s = manyBefore(type, get, count);
	consume(type);
	return s;
}

static void **someBefore(enum token_type type, void *(*get)(void), int *count)
{
	void **s;

	VectorBuilder builder = vectorBuilder_create();

	do {
		vectorBuilder_append(builder, get());
	} while (!check(type));

	s = vectorBuilder_freeze(builder, arena, count);
	vectorBuilder_destroy(builder);

	return s;
}

static void **someUntil(enum token_type type, void *(*get)(void), int *count)
{
	void **s = someBefore(type, get, count);
	consume(type);
	return s;
}

static void **someSepBy(enum token_type delim, void *(*get)(void), int *count)
{
	void **s;
	VectorBuilder builder = vectorBuilder_create();

	do {
		vectorBuilder_append(builder, get());
	} while (match(delim));

	s = vectorBuilder_freeze(builder, arena, count);
	vectorBuilder_destroy(builder);
	return s;
}

static void **manyUntilSepBy(
	enum token_type sentinel, enum token_type delim,
	void *(*get)(void), int *count
)
{
	void **s;
	VectorBuilder builder = vectorBuilder_create();

	if (!check(sentinel)) do {
		vectorBuilder_append(builder, get());
	} while (match(delim));
	consume(sentinel);

	s = vectorBuilder_freeze(builder, arena, count);
	vectorBuilder_destroy(builder);
	return s;
}

static void **someSingleFollowedBy(
	enum token_type tail,
	void *(*get)(void),
	int *count
)
{
	void **s;
	VectorBuilder builder = vectorBuilder_create();

	do {
		vectorBuilder_append(builder, get());
		consume(tail);
	} while (peek(tail));

	s = vectorBuilder_freeze(builder, arena, count);
	vectorBuilder_destroy(builder);
	return s;
}

static int parseIntFromToken (struct token_token token)
{
	int value = 0;
	int i;

	for (i = 0; i < token.length; i++) {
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

static char *parseStringLiteralFromToken(struct token_token token)
{
	int i;

	int count = 0;
	int cap;
	char *string = malloc(cap = 1);

	char *s;

	for (i = 1; i < token.length - 1; i++) {
		if (count == cap) {
			string = realloc(string, cap *= 2);
		}

		if (token.lexeme[i] != '\\') {
			string[count++] = token.lexeme[i];
		} else {
			char c;

			switch (token.lexeme[++i]) {
			case '0': c = '\0'; break;
			case 'n': c = '\n'; break;
			case 't': c = '\t'; break;
			case '\\': c = '\\'; break;
			case '\'': c = '\''; break;
			case '"': c = '"'; break;
			default: fprintf(stderr,
				"dev: UNIMPLEMENTED ESCAPE SEQUENCE '\\%c'\n",
				token.lexeme[i]);
				 abort();
			}

			string[count++] = c;
		}
	}
	string[count++] = '\0';

	s = arena_allocate(arena, count);
	memcpy(s, string, count);
	free(string);

	return s;
}

static char parseCharFromToken(struct token_token token)
{
	if (token.lexeme[1] != '\\') {
		return token.lexeme[1];
	}

	switch (token.lexeme[2]) {
	case '0': return '\0';
	case 'n': return '\n';
	case 't': return '\t';
	case '\\': return '\\';
	case '\'': return '\'';
	case '"': return '"';
	default:
		fprintf(stderr, "dev: UNIMPLEMENTED ESCAPE SEQUENCE '\\%c'\n",
			token.lexeme[2]);
		abort();
	}
}

static char *getIdentifier (void)
{
	return parseStringFromToken(consume(token_identifier));
}

static void *getIdentifier_void (void)
{
	return getIdentifier();
}

static struct ast_name *getNameUnqual(void)
{
	struct ast_name *name = createName(ast_nameUnqual);
	name->as.unqual.identifier = getIdentifier();
	return name;
}

static struct ast_name *getNameRel(void)
{
	struct ast_name *name = createName(ast_nameRel);

	name->as.rel.namespaces = (char**)someSingleFollowedBy(
		token_colonColon,
		getIdentifier_void, &name->as.rel.namespacec
	);

	name->as.rel.identifier = getIdentifier();

	return name;
}

static struct ast_name *getNameQual(void)
{
	struct ast_name *name = createName(ast_nameQual);

	name->as.qual.package = getIdentifier();
	consume(token_colon);

	name->as.qual.namespaces = (char **)someSingleFollowedBy(
		token_colonColon,
		getIdentifier_void, &name->as.qual.namespacec
	);

	name->as.qual.identifier = getIdentifier();

	return name;
}

static struct ast_name *getName(void)
{
	return
		peek(token_colon) ? getNameQual() :
		peek(token_colonColon) ? getNameRel() :
		getNameUnqual();
}

static struct ast_type *getTypeBool (void)
{
	consume(token_bool);
	return createType(ast_bool);
}

static struct ast_type *getTypeUlong (void)
{
	consume(token_ulong);
	return createType(ast_ulong);
}

static struct ast_type *getTypeStruct (void)
{
	struct ast_type *type = createType(ast_typeStruct);

	consume(token_struct);
	type->as.struct_.name = getName();

	consume(token_less);
	type->as.struct_.gparams = (struct ast_type **)manyUntilSepBy(
		token_greater, token_comma,
		getType_void, &type->as.struct_.gparamc
	);

	return type;
}

static struct ast_type *getTypeRecord (void)
{
	struct ast_type *type = createType(ast_typeRecord);

	consume(token_record);
	type->as.record.name = getName();

	consume(token_less);
	type->as.record.gparams = (struct ast_type **)manyUntilSepBy(
		token_greater, token_comma,
		getType_void, &type->as.record.gparamc
	);

	return type;
}

static struct ast_type *getTypePointer (void)
{
	struct ast_type *type = createType(ast_typePointer);

	consume(token_star);
	type->as.pointer.pointee = getType();

	return type;
}

static struct ast_type *getTypeParam (void)
{
	struct ast_type *type = createType(ast_typeParam);
	type->as.param.identifier = getIdentifier();
	return type;
}

static struct ast_type *getTypeChar(void)
{
	consume(token_char);
	return createType(ast_typeChar);
}

static struct ast_type *getTypeEnum(void)
{
	struct ast_type *type = createType(ast_typeEnum);
	consume(token_enum);
	type->as.enum_.name = getName();
	return type;
}

static struct ast_type *getTypeUnit(void)
{
	consume(token_unit);
	return createType(ast_typeUnit);
}

static struct ast_type *getType (void)
{
	switch (current->type) {
	case token_bool: return getTypeBool();
	case token_ulong: return getTypeUlong();
	case token_struct: return getTypeStruct();
	case token_record: return getTypeRecord();
	case token_star: return getTypePointer();
	case token_identifier: return getTypeParam();
	case token_char: return getTypeChar();
	case token_enum: return getTypeEnum();
	case token_unit: return getTypeUnit();
	default:
		expect("type");
		exit(1);
	}
}

static void *getType_void(void)
{
	return getType();
}

static struct ast_local *getLocal (void)
{
	struct ast_local *local = createLocal();
	local->identifier = getIdentifier();
	local->type = getType();
	return local;
}

static void *getLocal_void(void)
{
	return getLocal();
}

static struct ast_expression *getNumber (void)
{
	struct token_token token = consume(token_number);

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
	struct ast_expression *expression = createExpression(ast_var);
	expression->as.var.identifier = getIdentifier();
	return expression;
}

static struct ast_expression *getGroup (void)
{
	struct ast_expression *group = createExpression(ast_group);

	consume(token_lparen);
	group->as.group.expression = getExpression();
	consume(token_rparen);

	return group;
}

static struct ast_expression *getCharacter (void)
{
	struct ast_expression *e = createExpression(ast_character);
	e->as.character.value =
		parseCharFromToken(consume(token_character));
	return e;
}

static struct ast_expression *getArray (void)
{
	struct ast_expression *e = createExpression(ast_array);

	consume(token_lbrace);
	e->as.array.elements = (struct ast_expression **)someSepBy
		(token_comma, getExpression_void, &e->as.array.elementc);
	consume(token_rbrace);

	consume(token_less);
	e->as.array.elementType = getType();
	consume(token_greater);

	return e;
}

static struct ast_expression *getString(void)
{
	struct ast_expression *e = createExpression(ast_string);
	e->as.string.value =
		parseStringLiteralFromToken(consume(token_string));
	return e;
}

static struct ast_expression *getEnumerable(void)
{
	struct ast_expression *e = createExpression(ast_enumerable);
	consume(token_asperand);
	e->as.enumerable.enum_ = getName();
	consume(token_dot);
	e->as.enumerable.member = getIdentifier();
	return e;
}

static struct ast_expression *getUnit(void)
{
	consume(token_hash);
	return createExpression(ast_unit);
}

static struct ast_expression *getPrimary (void)
{
	switch (current->type) {
	case token_number: return getNumber();
	case token_true: return getBoolean();
	case token_false: return getBoolean();
	case token_identifier: return getVar();
	case token_lparen: return getGroup();
	case token_character: return getCharacter();
	case token_lbrace: return getArray();
	case token_string: return getString();
	case token_asperand: return getEnumerable();
	case token_hash: return getUnit();
	default:
		expect("expression");
		exit(1);
	}
}

static struct ast_expression *getCallOrAccessOrIndex (void)
{
	struct ast_expression *expression = getPrimary();

	while (
		check(token_lparen) ||
		check(token_dot) ||
		check(token_lbracket)
	) {
		if (check(token_lparen)) {
			struct ast_expression *e = createExpression(ast_call);

			int argc;
			void **args;

			int gparamc;
			void **gparams;

			consume(token_lparen);
			args = manyUntilSepBy(
				token_rparen, token_comma,
				getExpression_void, &argc
			);

			consume(token_less);
			gparams = manyUntilSepBy(
				token_greater, token_comma,
				getType_void, &gparamc
			);

			e = createExpression(ast_call);
			e->as.call.callee = expression;
			e->as.call.args = (struct ast_expression **)args;
			e->as.call.argc = argc;
			e->as.call.gparams = (struct ast_type **)gparams;
			e->as.call.gparamc = gparamc;
			expression = e;
		}
		if (match(token_dot)) {
			struct ast_expression *access =
				createExpression(ast_access);
			access->as.access.member =
				parseStringFromToken(
					consume(token_identifier)
				);
			access->as.access.expression = expression;
			expression = access;
		}
		if (check(token_lbracket)) {
			struct ast_expression *e = createExpression(ast_index);
			e->as.index.left = expression;
			consume(token_lbracket);
			e->as.index.right = getExpression();
			consume(token_rbracket);
			expression = e;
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
	if (match(token_and)) {
		struct ast_expression *ref = createExpression(ast_ref);
		ref->as.ref.expression = getUnary();
		return ref;
	}
	if (match(token_star)) {
		struct ast_expression *deref = createExpression(ast_deref);
		deref->as.deref.expression = getUnary();
		return deref;
	}
	return getCallOrAccessOrIndex();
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

static void *getExpression_void (void)
{
	return getExpression();
}

static struct ast_statement *getExpstm (void)
{
	struct ast_statement *statement = createStatement(ast_expstm);
	statement->as.expstm.expression = getExpression();
	consume(token_semicolon);
	return statement;
}

static struct ast_statement *getReturn (void)
{
	struct ast_statement *statement = createStatement(ast_return);

	consume(token_return);
	statement->as.return_.expression = getExpression();
	consume(token_semicolon);

	return statement;
}

static struct ast_statement *getBlock (void)
{
	struct ast_statement *block = createStatement(ast_block);

	void **stmts;
	int stmtc;

	consume(token_lbrace);
	stmts = manyUntil(token_rbrace, getStatement_void, &stmtc);

	block->as.block.stmts = (struct ast_statement **)stmts;
	block->as.block.stmtc = stmtc;
	return block;
}

static struct ast_statement *getWhile (void)
{
	struct ast_statement *statement;
	struct ast_expression *condition;
	struct ast_statement *body;

	consume(token_while);
	consume(token_lparen);
	condition = getExpression();
	consume(token_rparen);
	body = getStatement();

	statement = createStatement(ast_while);
	statement->as.while_.condition = condition;
	statement->as.while_.body = body;
	return statement;
}

static struct ast_statement *getIf (void)
{
	struct ast_statement *statement;
	struct ast_statement *ifbody, *elsebody;
	struct ast_expression *condition;

	consume(token_if);
	consume(token_lparen);
	condition = getExpression();
	consume(token_rparen);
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

static void* getStatement_void (void)
{
	return getStatement();
}

static struct ast_declaration *getFunction (void)
{
	struct ast_declaration *declaration = createDeclaration(ast_fn);

	struct token_token identifierToken;
	char *identifier;
	struct ast_type *returnType;
	struct ast_block body;

	consume(token_fn);
	identifierToken = consume(token_identifier);
	identifier = parseStringFromToken(identifierToken);

	consume(token_lparen);
	declaration->as.fn.params = (struct ast_local **)manyUntilSepBy(
		token_rparen, token_comma,
		getLocal_void, &declaration->as.fn.paramc
	);

	consume(token_less);
	declaration->as.fn.gparams = (char **)manyUntilSepBy(
		token_greater, token_comma,
		getIdentifier_void, &declaration->as.fn.gparamc
	);

	returnType = getType();

	consume(token_lbrace);
	declaration->as.fn.locals = (struct ast_local **)manyUntil
		(token_rbrace, getLocal_void, &declaration->as.fn.localc);

	body = getBlock()->as.block;

	declaration->as.fn.identifier = identifier;
	declaration->as.fn.returnType = returnType;
	declaration->as.fn.body = body;

	return declaration;
}

static struct ast_declaration *getDeclarationStruct (void)
{
	struct ast_declaration *d = createDeclaration(ast_declarationStruct);

	consume(token_struct);
	d->as.struct_.identifier =
		parseStringFromToken(consume(token_identifier));

	consume(token_less);
	d->as.struct_.gparams = (char **)manyUntilSepBy(
		token_greater, token_comma,
		getIdentifier_void, &d->as.struct_.gparamc
	);

	consume(token_lbrace);
	d->as.struct_.members = (struct ast_local **)manyUntil
		(token_rbrace, getLocal_void, &d->as.struct_.memberc);

	return d;
}

static struct ast_declaration *getDeclarationRecord (void)
{
	struct ast_declaration *d = createDeclaration(ast_declarationRecord);

	consume(token_record);
	d->as.record.identifier =
		parseStringFromToken(consume(token_identifier));

	consume(token_less);
	d->as.record.gparams = (char **)manyUntilSepBy(
		token_greater, token_comma,
		getIdentifier_void, &d->as.record.gparamc
	);

	consume(token_lbrace);
	d->as.record.members = (struct ast_local **)manyUntil
		(token_rbrace, getLocal_void, &d->as.record.memberc);

	return d;
}

static struct ast_declaration *getDeclarationEnum(void)
{
	struct ast_declaration *d = createDeclaration(ast_declarationEnum);

	consume(token_enum);
	d->as.enum_.identifier = getIdentifier();

	consume(token_lbrace);
	d->as.enum_.members = (char **)someUntil
		(token_rbrace, getIdentifier_void, &d->as.enum_.memberc);

	return d;
}

static struct ast_declaration *getDeclaration (void)
{
	switch (current->type) {
	case token_fn: return getFunction();
	case token_struct: return getDeclarationStruct();
	case token_record: return getDeclarationRecord();
	case token_enum: return getDeclarationEnum();
	default:
		expect("declaration");
		exit(1);
	}
}

static void *getDeclaration_void (void)
{
	return getDeclaration();
}

struct ast_ast *parser_parse (struct token_token *tokens, Arena astArena)
{
	struct ast_ast *ast;

	arena = astArena;
	current = tokens;

	ast = arena_allocate(arena, sizeof(*ast));

	consume(token_package);
	ast->package = getIdentifier();

	consume(token_namespace);
	ast->namespaces = (char **)someSepBy
		(token_colonColon, getIdentifier_void, &ast->namespacec);

	consume(token_import);
	consume(token_lbrace);
	ast->imports = (char **)manyUntil
		(token_rbrace, getIdentifier_void, &ast->importc);

	consume(token_export);
	consume(token_lbrace);
	ast->exports = (char **)manyUntil
		(token_rbrace, getIdentifier_void, &ast->exportc);

	ast->declarations = (struct ast_declaration **)manyUntil
		(token_eof, getDeclaration_void, &ast->declarationc);

	return ast;
}
