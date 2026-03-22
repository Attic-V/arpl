#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "arpl/err.h"
#include "arpl/linked_list.h"
#include "arpl/memory.h"
#include "arpl/parser.h"

static AstExpression *getExpression (void);
static AstStatement *getStatement (void);
static AstDeclaration *getDeclaration (void);

typedef struct {
	struct token_token *tokens;
	int current;
} Parser;

static Parser parser;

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

static DataType *getType (void)
{
	struct token_token token = parser.tokens[parser.current++];
	switch (token.type) {
		case token_ulong: return dataType_initULong();
		case token_bool: return dataType_initBoolean();
		default:;
	}
	err(token, "expected type");
	exit(1);
}

static AstExpression *getExpressionPrimary (void)
{
	struct token_token token = parser.tokens[parser.current++];
	switch (token.type) {
		case token_number:
			return ast_initExpressionNumber(token);
		case token_lparen: {
			AstExpression *expression = getExpression();
			consume(token_rparen, "expected ')'");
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

static AstExpression *getExpressionCall (void)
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
		struct token_token rparen =
			consume(token_rparen, "expected ')'");
		e = ast_initExpressionCall(e, lparen, rparen, arguments);
	}
	return e;
}

static AstExpression *getExpressionUnaryPrefix (void)
{
	if (check(token_bang) || check(token_minus)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionUnaryPrefix();
		return ast_initExpressionPrefix(operator, right);
	}
	return getExpressionCall();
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

static AstExpression *getExpressionRelational (void)
{
	AstExpression *expression = getExpressionSum();
	while (check(token_less)) {
		struct token_token op = parser.tokens[parser.current++];
		AstExpression *right = getExpressionSum();
		expression = ast_initExpressionBinary(expression, right, op);
	}
	return expression;
}

static AstExpression *getExpressionEquality (void)
{
	AstExpression *expression = getExpressionRelational();
	while (check(token_equalEqual)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpressionRelational();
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

static AstExpression *getExpressionAssign (void)
{
	AstExpression *expression = getExpressionOrLogical();
	while (check(token_equal)) {
		struct token_token operator = parser.tokens[parser.current++];
		AstExpression *right = getExpression();
		expression = ast_initExpressionAssign(expression, right, operator);
	}
	return expression;
}

static AstExpression *getExpression (void)
{
	return getExpressionAssign();
}

static AstStatement *getStatementBlock (void)
{
	consume(token_lbrace, "expected '{'");
	AstStatement *statements = NULL;
	while (!check(token_rbrace)) {
		AstStatement *statement = getStatement();
		dll_shove(statements, statement);
	}
	consume(token_rbrace, "expected '}'");
	dll_rewind(statements);
	return ast_initStatementBlock(statements);
}

static AstStatement *getStatementExpr (void)
{
	AstStatement *statement = ast_initStatementExpr(getExpression());
	consume(token_semicolon, "expected ';'");
	return statement;
}

static AstStatement *getStatementIfE (void)
{
	struct token_token keyword = consume(token_if, "expected 'if'");
	consume(token_lparen, "expected '('");
	AstExpression *condition = getExpression();
	consume(token_rparen, "expected ')'");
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
	struct token_token keyword = consume(token_return, "expected 'return'");
	AstExpression *expression = NULL;
	if (!check(token_semicolon)) {
		expression = getExpression();
	}
	consume(token_semicolon, "expected ';'");
	return ast_initStatementReturnE(keyword, expression);
}

static AstStatement *getStatementVar (void)
{
	consume(token_var, "expected 'var'");
	struct token_token identifier =
		consume(token_identifier, "expected identifier");
	DataType *type = getType();
	consume(token_semicolon, "expected ';'");
	return ast_initStatementVar(identifier, type);
}

static AstStatement *getStatementWhileC (void)
{
	struct token_token keyword = consume(token_while, "expected 'while'");
	consume(token_lparen, "expected '('");
	AstExpression *condition = getExpression();
	consume(token_rparen, "expected ')'");
	AstStatement *statement = NULL;
	if (check(token_semicolon)) {
		parser.current++;
	} else {
		statement = getStatement();
	}
	return ast_initStatementWhileC(condition, statement, keyword);
}

static AstStatement *getStatement (void)
{
	switch (parser.tokens[parser.current].type) {
		case token_if: return getStatementIfE();
		case token_lbrace: return getStatementBlock();
		case token_return: return getStatementReturnE();
		case token_var: return getStatementVar();
		case token_while: return getStatementWhileC();
		default: return getStatementExpr();
	}
}

static AstParameter *getParameter (void)
{
	struct token_token identifier =
		consume(token_identifier, "expected identifier");
	DataType *type = getType();
	return ast_initParameter(identifier, type);
}

static AstDeclaration *getDeclarationFunction (void)
{
	struct token_token keyword = consume(token_fn, "expected 'fn'");
	struct token_token identifier =
		consume(token_identifier, "expected identifier");

	consume(token_lparen, "expected '('");
	AstParameter *parameters = NULL;
	if (!check(token_rparen)) {
		do {
			AstParameter *parameter = getParameter();
			dll_shove(parameters, parameter);
		} while (match(token_comma));
	}
	dll_rewind(parameters);
	consume(token_rparen, "expected ')'");
	DataType *returnType = getType();
	return ast_initDeclarationFunction(keyword, identifier, getStatementBlock(), returnType, parameters);
}

static AstDeclaration *getDeclaration (void)
{
	switch (parser.tokens[parser.current].type) {
		case token_fn: return getDeclarationFunction();
		default:;
	}
	err(parser.tokens[parser.current], "expected start of declaration");
	exit(1);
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

Ast *parse (struct token_token *tokens)
{
	parser.tokens = tokens;
	parser.current = 0;

	AstRoot *root = getRoot();
	Ast *ast = ast_init(root);

	return ast;
}
