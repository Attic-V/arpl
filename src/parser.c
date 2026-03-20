#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "arpl/err.h"
#include "arpl/linked_list.h"
#include "arpl/memory.h"
#include "arpl/parser.h"

static AstRoot *getRoot (void);

static AstDeclaration *getDeclaration (void);
static AstDeclaration *getDeclarationFunction (void);
static AstDeclaration *getDeclarationStructD (void);

static AstStatement *getStatement (void);
static AstStatement *getStatementBlock (void);
static AstStatement *getStatementBreakL (void);
static AstStatement *getStatementContinueL (void);
static AstStatement *getStatementExpr (void);
static AstStatement *getStatementIfE (void);
static AstStatement *getStatementReturnE (void);
static AstStatement *getStatementVar (void);
static AstStatement *getStatementWhileC (void);

static AstExpression *getExpression (void);
static AstExpression *getExpressionAndBitwise (void);
static AstExpression *getExpressionAndLogical (void);
static AstExpression *getExpressionCallOrAccess (void);
static AstExpression *getExpressionAssign (void);
static AstExpression *getExpressionCast (void);
static AstExpression *getExpressionEquality (void);
static AstExpression *getExpressionOrBitwise (void);
static AstExpression *getExpressionOrLogical (void);
static AstExpression *getExpressionPrimary (void);
static AstExpression *getExpressionProduct (void);
static AstExpression *getExpressionRelational (void);
static AstExpression *getExpressionShift (void);
static AstExpression *getExpressionSum (void);
static AstExpression *getExpressionTernary (void);
static AstExpression *getExpressionUnaryPrefix (void);
static AstExpression *getExpressionXor (void);

static AstArgument *getArgument (void);
static AstParameter *getParameter (void);

static DataType *getType (void);

static bool check (enum token_type type);
static bool match (enum token_type type);
static struct token_token consume (enum token_type type, char *format, ...);

#define expect(ttype, str) \
	consume(token_##ttype, "expected "#str)

typedef struct {
	struct token_token *tokens;
	int current;
} Parser;

static Parser parser;

Ast *parse (struct token_token *tokens)
{
	parser.tokens = tokens;
	parser.current = 0;

	AstRoot *root = getRoot();
	Ast *ast = ast_init(root);

	return ast;
}

static AstRoot *getRoot (void)
{
	AstDeclaration *declarations = NULL;
	while (!check(token_eof)) {
		AstDeclaration *declaration = getDeclaration();
		dll_shove(declarations, declaration);
	}
	dll_rewind(declarations);
	return ast_initRoot(declarations);
}

static AstDeclaration *getDeclaration (void)
{
	switch (parser.tokens[parser.current].type) {
		case token_fn: return getDeclarationFunction();
		case token_struct: return getDeclarationStructD();
		default:;
	}
	err(parser.tokens[parser.current], "expected start of declaration");
	exit(1);
}

static AstDeclaration *getDeclarationFunction (void)
{
	struct token_token keyword = expect(fn, 'fn');
	struct token_token identifier = expect(identifier, identifier);
	expect(lparen, '(');
	AstParameter *parameters = NULL;
	if (!check(token_rparen)) {
		do {
			AstParameter *parameter = getParameter();
			dll_shove(parameters, parameter);
		} while (match(token_comma));
	}
	dll_rewind(parameters);
	expect(rparen, ')');
	DataType *returnType = getType();
	return ast_initDeclarationFunction(keyword, identifier, getStatementBlock(), returnType, parameters);
}

static AstDeclaration *getDeclarationStructD (void)
{
	struct token_token keyword = expect(struct, 'struct');
	struct token_token identifier = expect(identifier, identifier);
	expect(lbrace, '{');
	AstParameter *members = NULL;
	while (!match(token_rbrace)) {
		AstParameter *member = getParameter();
		dll_shove(members, member);
	}
	dll_rewind(members);
	return ast_initDeclarationStructD(keyword, identifier, members);
}

static AstStatement *getStatement (void)
{
	switch (parser.tokens[parser.current].type) {
		case token_break: return getStatementBreakL();
		case token_continue: return getStatementContinueL();
		case token_if: return getStatementIfE();
		case token_lbrace: return getStatementBlock();
		case token_return: return getStatementReturnE();
		case token_var: return getStatementVar();
		case token_while: return getStatementWhileC();
		default: return getStatementExpr();
	}
}

static AstStatement *getStatementBlock (void)
{
	expect(lbrace, '{');
	AstStatement *statements = NULL;
	while (!check(token_rbrace)) {
		AstStatement *statement = getStatement();
		dll_shove(statements, statement);
	}
	expect(rbrace, '}');
	dll_rewind(statements);
	return ast_initStatementBlock(statements);
}

static AstStatement *getStatementBreakL (void)
{
	struct token_token keyword = expect(break, 'break');
	expect(semicolon, ';');
	return ast_initStatementBreakL(keyword);
}

static AstStatement *getStatementContinueL (void)
{
	struct token_token keyword = expect(continue, 'continue');
	expect(semicolon, ';');
	return ast_initStatementContinueL(keyword);
}

static AstStatement *getStatementExpr (void)
{
	AstStatement *statement = ast_initStatementExpr(getExpression());
	expect(semicolon, ';');
	return statement;
}

static AstStatement *getStatementIfE (void)
{
	struct token_token keyword = expect(if, 'if');
	expect(lparen, '(');
	AstExpression *condition = getExpression();
	expect(rparen, ')');
	AstStatement *a = getStatement();
	AstStatement *b = NULL;
	if (check(token_else)) {
		parser.current++;
		b = getStatement();
	}
	return ast_initStatementIfE(condition, a, b, keyword);
}

static AstStatement *getStatementReturnE (void)
{
	struct token_token keyword = expect(return, 'return');
	AstExpression *expression = NULL;
	if (!check(token_semicolon)) {
		expression = getExpression();
	}
	expect(semicolon, ';');
	return ast_initStatementReturnE(keyword, expression);
}

static AstStatement *getStatementVar (void)
{
	expect(var, 'var');
	struct token_token identifier = expect(identifier, identifier);
	DataType *type = getType();
	if (check(token_equal)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *expression = getExpression();
		expect(semicolon, ';');
		return ast_initStatementInit(identifier, type, expression, operator);
	} else {
		expect(semicolon, ';');
		return ast_initStatementVar(identifier, type);
	}
}

static AstStatement *getStatementWhileC (void)
{
	struct token_token keyword = expect(while, 'while');
	expect(lparen, '(');
	AstExpression *condition = getExpression();
	expect(rparen, ')');
	AstStatement *statement = NULL;
	if (check(token_semicolon)) {
		parser.current++;
	} else {
		statement = getStatement();
	}
	return ast_initStatementWhileC(condition, statement, keyword);
}

static AstExpression *getExpression (void)
{
	return getExpressionAssign();
}

static AstExpression *getExpressionAssign (void)
{
	AstExpression *expression = getExpressionTernary();
	while (check(token_equal) || check(token_plusEqual) || check(token_minusEqual) || check(token_starEqual)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpression();
		expression = ast_initExpressionAssign(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionTernary (void)
{
	AstExpression *expression = getExpressionCast();
	if (check(token_question)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *a = getExpressionCast();
		expect(colon, ':');
		AstExpression *b = getExpressionTernary();
		expression = ast_initExpressionTernary(expression, a, b, operator);
	}
	return expression;
}

static AstExpression *getExpressionCast (void)
{
	AstExpression *left = getExpressionOrLogical();
	while (check(token_minusGreater)) {
		struct token_token operator = parser.tokens[parser.current++];
		DataType *to = getType();
		left = ast_initExpressionCast(left, operator, to);
	}
	return left;
}

static AstExpression *getExpressionOrLogical (void)
{
	AstExpression *expression = getExpressionAndLogical();
	while (check(token_pipePipe)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionAndLogical();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionAndLogical (void)
{
	AstExpression *expression = getExpressionEquality();
	while (check(token_andAnd)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionEquality();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionEquality (void)
{
	AstExpression *expression = getExpressionRelational();
	while (check(token_equalEqual) || check(token_bangEqual)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionRelational();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionRelational (void)
{
	AstExpression *expression = getExpressionShift();
	while (check(token_less) || check(token_lessEqual)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionShift();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionShift (void)
{
	AstExpression *expression = getExpressionOrBitwise();
	while (check(token_lessLess) || check(token_greaterGreater)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionOrBitwise();
		expression  = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionOrBitwise (void)
{
	AstExpression *expression = getExpressionXor();
	while (check(token_pipe)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionXor();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionXor (void)
{
	AstExpression *expression = getExpressionAndBitwise();
	while (check(token_caret)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionAndBitwise();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionAndBitwise (void)
{
	AstExpression *expression = getExpressionSum();
	while (check(token_and)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionSum();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionSum (void)
{
	AstExpression *expression = getExpressionProduct();
	while (check(token_plus) || check(token_minus)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionProduct();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionProduct (void)
{
	AstExpression *expression = getExpressionUnaryPrefix();
	while (check(token_star)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionUnaryPrefix();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionUnaryPrefix (void)
{
	if (
		check(token_and) || check(token_bang) ||
		check(token_minus) || check(token_star) ||
		check(token_tilde)
	) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionUnaryPrefix();
		return ast_initExpressionPrefix(operator, right);
	}
	return getExpressionCallOrAccess();
}

static AstExpression *getExpressionCallOrAccess (void)
{
	AstExpression *e = getExpressionPrimary();
	if (match(token_lparen)) {
		struct token_token lparen = parser.tokens[parser.current - 1];
		AstArgument *arguments = NULL;
		if (!check(token_rparen)) {
			do {
				AstArgument *argument = getArgument();
				dll_shove(arguments, argument);
			} while (match(token_comma));
		}
		dll_rewind(arguments);
		struct token_token rparen = expect(rparen, ')');
		e = ast_initExpressionCall(e, lparen, rparen, arguments);
	}
	while (match(token_dot) || match(token_dotDot)) {
		struct token_token operator = parser.tokens[parser.current - 1];
		struct token_token mToken = expect(identifier, member);
		e = ast_initExpressionAccess(e, operator, mToken);
	}
	return e;
}

static AstExpression *getExpressionPrimary (void)
{
	struct token_token token = parser.tokens[parser.current++];
	switch (token.type) {
		case token_number:
			return ast_initExpressionNumber(token);
		case token_lparen: {
			AstExpression *expression = getExpression();
			expect(rparen, ')');
			return expression;
		}
		case token_true:
			return ast_initExpressionBoolean(true);
		case token_false:
			return ast_initExpressionBoolean(false);
		case token_identifier:
			return ast_initExpressionVar(token);
		default:;
	}
	err(token, "expected expression");
	exit(1);
}

static AstArgument *getArgument (void)
{
	return ast_initArgument(getExpression());
}

static AstParameter *getParameter (void)
{
	struct token_token identifier = expect(identifier, identifier);
	DataType *type = getType();
	return ast_initParameter(identifier, type);
}

static DataType *getType (void)
{
	struct token_token token = parser.tokens[parser.current++];
	switch (token.type) {
		case token_u16: return dataType_initU16();
		case token_u32: return dataType_initU32();
		case token_u64: return dataType_initU64();
		case token_u8: return dataType_initU8();
		case token_i16: return dataType_initI16();
		case token_i32: return dataType_initI32();
		case token_i64: return dataType_initI64();
		case token_i8: return dataType_initI8();
		case token_bool: return dataType_initBoolean();
		case token_star: return dataType_initPointer(getType());
		case token_struct: return dataType_initStruct(expect(identifier, identifier), NULL);
		default:;
	}
	err(token, "expected type");
	exit(1);
}

static bool check (enum token_type type)
{
	return parser.tokens[parser.current].type == type;
}

static bool match (enum token_type type)
{
	if (check(type)) {
		parser.current++;
		return true;
	}
	return false;
}

static struct token_token consume (enum token_type type, char *format, ...)
{
	struct token_token token = parser.tokens[parser.current++];
	if (token.type != type) {
		va_list args;
		va_start(args, format);
		verr(token, format, args);
		va_end(args);
		exit(1);
	}
	return token;
}
