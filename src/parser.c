#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "err.h"
#include "linked_list.h"
#include "parser.h"

static AstRoot *getRoot (void);

static AstDeclaration *getDeclaration (void);
static AstDeclaration *getDeclarationFunction (void);
static AstDeclaration *getDeclarationStructD (void);

static AstStatement *getStatement (void);
static AstStatement *getStatementBlock (void);
static AstStatement *getStatementExpr (void);
static AstStatement *getStatementIfE (void);
static AstStatement *getStatementReturnE (void);
static AstStatement *getStatementVar (void);
static AstStatement *getStatementWhileC (void);

static AstExpression *getExpression (void);
static AstExpression *getExpressionAndLogical (void);
static AstExpression *getExpressionCallOrAccess (void);
static AstExpression *getExpressionAssign (void);
static AstExpression *getExpressionEquality (void);
static AstExpression *getExpressionOrLogical (void);
static AstExpression *getExpressionPrimary (void);
static AstExpression *getExpressionProduct (void);
static AstExpression *getExpressionRelational (void);
static AstExpression *getExpressionSum (void);
static AstExpression *getExpressionUnaryPrefix (void);

static AstArgument *getArgument (void);
static AstParameter *getParameter (void);

static DataType *getType (void);

static bool check (TokenType type);
static bool match (TokenType type);
static Token consume (TokenType type, char *format, ...);

#define expect(ttype, str) \
	consume(TT_##ttype, "expected "#str)

typedef struct {
	Token *tokens;
	int current;
} Parser;

static Parser parser;

Ast *parse (Token *tokens)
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
	while (!check(TT_EOF)) {
		AstDeclaration *declaration = getDeclaration();
		dll_shove(declarations, declaration);
	}
	dll_rewind(declarations);
	return ast_initRoot(declarations);
}

static AstDeclaration *getDeclaration (void)
{
	switch (parser.tokens[parser.current].type) {
		case TT_Fn: return getDeclarationFunction();
		case TT_Struct: return getDeclarationStructD();
		default:;
	}
	err(parser.tokens[parser.current], "expected start of declaration");
	exit(1);
}

static AstDeclaration *getDeclarationFunction (void)
{
	Token keyword = expect(Fn, 'fn');
	Token identifier = expect(Identifier, identifier);
	expect(LParen, '(');
	AstParameter *parameters = NULL;
	if (!check(TT_RParen)) {
		do {
			AstParameter *parameter = getParameter();
			dll_shove(parameters, parameter);
		} while (match(TT_Comma));
	}
	dll_rewind(parameters);
	expect(RParen, ')');
	DataType *returnType = getType();
	return ast_initDeclarationFunction(keyword, identifier, getStatementBlock(), returnType, parameters);
}

static AstDeclaration *getDeclarationStructD (void)
{
	Token keyword = expect(Struct, 'struct');
	Token identifier = expect(Identifier, identifier);
	expect(LBrace, '{');
	AstParameter *members = NULL;
	while (!match(TT_RBrace)) {
		AstParameter *member = getParameter();
		dll_shove(members, member);
	}
	dll_rewind(members);
	return ast_initDeclarationStructD(keyword, identifier, members);
}

static AstStatement *getStatement (void)
{
	switch (parser.tokens[parser.current].type) {
		case TT_If: return getStatementIfE();
		case TT_LBrace: return getStatementBlock();
		case TT_Return: return getStatementReturnE();
		case TT_Var: return getStatementVar();
		case TT_While: return getStatementWhileC();
		default: return getStatementExpr();
	}
}

static AstStatement *getStatementBlock (void)
{
	expect(LBrace, '{');
	AstStatement *statements = NULL;
	while (!check(TT_RBrace)) {
		AstStatement *statement = getStatement();
		dll_shove(statements, statement);
	}
	expect(RBrace, '}');
	dll_rewind(statements);
	return ast_initStatementBlock(statements);
}

static AstStatement *getStatementExpr (void)
{
	AstStatement *statement = ast_initStatementExpr(getExpression());
	expect(Semicolon, ';');
	return statement;
}

static AstStatement *getStatementIfE (void)
{
	Token keyword = expect(If, 'if');
	expect(LParen, '(');
	AstExpression *condition = getExpression();
	expect(RParen, ')');
	AstStatement *a = getStatement();
	return ast_initStatementIfE(condition, a, keyword);
}

static AstStatement *getStatementReturnE (void)
{
	Token keyword = expect(Return, 'return');
	AstExpression *expression = NULL;
	if (!check(TT_Semicolon)) {
		expression = getExpression();
	}
	expect(Semicolon, ';');
	return ast_initStatementReturnE(keyword, expression);
}

static AstStatement *getStatementVar (void)
{
	expect(Var, 'var');
	Token identifier = expect(Identifier, identifier);
	DataType *type = getType();
	expect(Semicolon, ';');
	return ast_initStatementVar(identifier, type);
}

static AstStatement *getStatementWhileC (void)
{
	Token keyword = expect(While, 'while');
	expect(LParen, '(');
	AstExpression *condition = getExpression();
	expect(RParen, ')');
	AstStatement *statement = NULL;
	if (check(TT_Semicolon)) {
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
	AstExpression *expression = getExpressionOrLogical();
	while (check(TT_Equal)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpression();
		expression = ast_initExpressionAssign(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionOrLogical (void)
{
	AstExpression *expression = getExpressionAndLogical();
	while (check(TT_Pipe_Pipe)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionAndLogical();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionAndLogical (void)
{
	AstExpression *expression = getExpressionEquality();
	while (check(TT_And_And)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionEquality();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionEquality (void)
{
	AstExpression *expression = getExpressionRelational();
	while (check(TT_Equal_Equal)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionRelational();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionRelational (void)
{
	AstExpression *expression = getExpressionSum();
	while (check(TT_Less)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionSum();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionSum (void)
{
	AstExpression *expression = getExpressionProduct();
	while (check(TT_Plus) || check(TT_Minus)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionProduct();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionProduct (void)
{
	AstExpression *expression = getExpressionUnaryPrefix();
	while (check(TT_Star)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionUnaryPrefix();
		expression = ast_initExpressionBinary(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpressionUnaryPrefix (void)
{
	if (check(TT_Minus) || check(TT_Bang) || check(TT_And) || check(TT_Star)) {
		Token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionUnaryPrefix();
		return ast_initExpressionPrefix(operator, right);
	}
	return getExpressionCallOrAccess();
}

static AstExpression *getExpressionCallOrAccess (void)
{
	AstExpression *e = getExpressionPrimary();
	if (match(TT_LParen)) {
		Token lparen = parser.tokens[parser.current - 1];
		AstArgument *arguments = NULL;
		if (!check(TT_RParen)) {
			do {
				AstArgument *argument = getArgument();
				dll_shove(arguments, argument);
			} while (match(TT_Comma));
		}
		dll_rewind(arguments);
		Token rparen = expect(RParen, ')');
		e = ast_initExpressionCall(e, lparen, rparen, arguments);
	}
	while (match(TT_Dot)) {
		Token operator = parser.tokens[parser.current - 1];
		Token mToken = expect(Identifier, member);
		e = ast_initExpressionAccess(e, operator, mToken);
	}
	return e;
}

static AstExpression *getExpressionPrimary (void)
{
	Token token = parser.tokens[parser.current++];
	switch (token.type) {
		case TT_Number:
			return ast_initExpressionNumber(token);
		case TT_LParen: {
			AstExpression *expression = getExpression();
			expect(RParen, ')');
			return expression;
		}
		case TT_True:
			return ast_initExpressionBoolean(true);
		case TT_False:
			return ast_initExpressionBoolean(false);
		case TT_Identifier:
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
	Token identifier = expect(Identifier, identifier);
	DataType *type = getType();
	return ast_initParameter(identifier, type);
}

static DataType *getType (void)
{
	Token token = parser.tokens[parser.current++];
	switch (token.type) {
		case TT_U64: return dataType_initU64();
		case TT_Bool: return dataType_initBoolean();
		case TT_Star: return dataType_initPointer(getType());
		case TT_Struct: return dataType_initStruct(expect(Identifier, identifier), NULL);
		default:;
	}
	err(token, "expected type");
	exit(1);
}

static bool check (TokenType type)
{
	return parser.tokens[parser.current].type == type;
}

static bool match (TokenType type)
{
	if (check(type)) {
		parser.current++;
		return true;
	}
	return false;
}

static Token consume (TokenType type, char *format, ...)
{
	Token token = parser.tokens[parser.current++];
	if (token.type != type) {
		va_list args;
		va_start(args, format);
		verr(token, format, args);
		va_end(args);
		exit(1);
	}
	return token;
}
