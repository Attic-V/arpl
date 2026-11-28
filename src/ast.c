#include <stdlib.h>

#include "ast.h"
#include "linked_list.h"

static AstDeclaration *ast_initDeclaration (AstDeclarationType type);
static AstStatement *ast_initStatement (AstStatementType type);
static AstExpression *ast_initExpression (AstExpressionType type);

static AstDeclarationFunction *astDeclaration_initFunction (Token keyword, Token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters);
static AstDeclarationStructD *astDeclaration_initStructD (Token keyword, Token identifier, AstParameter *members);

static AstStatementBlock *astStatement_initBlock (AstStatement *children);
static AstStatementExpr *astStatement_initExpr (AstExpression *expression);
static AstStatementIfE *astStatement_initIfE(AstExpression *condition, AstStatement *a, Token keyword);
static AstStatementReturnE *astStatement_initReturnE (Token keyword, AstExpression *expression);
static AstStatementVar *astStatement_initVar (Token identifier, DataType *type);
static AstStatementWhileC *astStatement_initWhileC (AstExpression *condition, AstStatement *a, Token keyword);

static AstExpressionAccess *astExpression_initAccess (AstExpression *e, Token op, Token mToken);
static AstExpressionAssign *astExpression_initAssign (AstExpression *a, AstExpression *b, Token operator);
static AstExpressionBinary *astExpression_initBinary (AstExpression *a, AstExpression *b, Token operator);
static AstExpressionCall *astExpression_initCall (AstExpression *e, Token lparen, Token rparen, AstArgument *arguments);
static AstExpressionBoolean *astExpression_initBoolean (bool value);
static AstExpressionNumber *astExpression_initNumber (Token value);
static AstExpressionPrefix *astExpression_initPrefix (Token operator, AstExpression *e);
static AstExpressionVar *astExpression_initVar (Token identifier);

Ast *ast_init (AstRoot *root)
{
	Ast *ast = malloc(sizeof(*ast));
	ast->root = root;
	return ast;
}

AstRoot *ast_initRoot (AstDeclaration *declarations)
{
	AstRoot *root = malloc(sizeof(*root));
	root->declarations = declarations;
	return root;
}

AstDeclaration *ast_initDeclaration (AstDeclarationType type)
{
	AstDeclaration *d = malloc(sizeof(*d));
	d->type = type;
	dll_init(d);
	return d;
}

AstStatement *ast_initStatement (AstStatementType type)
{
	AstStatement *s = malloc(sizeof(*s));
	s->type = type;
	dll_init(s);
	return s;
}

AstExpression *ast_initExpression (AstExpressionType type)
{
	AstExpression *e = malloc(sizeof(*e));
	e->type = type;
	e->dataType = malloc(sizeof(*e->dataType));
	e->modifiable = false;
	return e;
}

AstDeclaration *ast_initDeclarationFunction (Token keyword, Token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters)
{
	AstDeclaration *declaration = ast_initDeclaration(AstDeclaration_Function);
	declaration->as.function = astDeclaration_initFunction(keyword, identifier, body, returnType, parameters);
	return declaration;
}

AstDeclaration *ast_initDeclarationStructD (Token keyword, Token identifier, AstParameter *members)
{
	AstDeclaration *declaration = ast_initDeclaration(AstDeclaration_StructD);
	declaration->as.structD = astDeclaration_initStructD(keyword, identifier, members);
	return declaration;
}

AstStatement *ast_initStatementBlock (AstStatement *children)
{
	AstStatement *statement = ast_initStatement(AstStatement_Block);
	statement->as.block = astStatement_initBlock(children);
	return statement;
}

AstStatement *ast_initStatementExpr (AstExpression *expression)
{
	AstStatement *statement = ast_initStatement(AstStatement_Expr);
	statement->as.expr = astStatement_initExpr(expression);
	return statement;
}

AstStatement *ast_initStatementIfE(AstExpression *condition, AstStatement *a, Token keyword)
{
	AstStatement *statement = ast_initStatement(AstStatement_IfE);
	statement->as.ifE = astStatement_initIfE(condition, a, keyword);
	return statement;
}

AstStatement *ast_initStatementReturnE (Token keyword, AstExpression *expression)
{
	AstStatement *statement = ast_initStatement(AstStatement_ReturnE);
	statement->as.returnE = astStatement_initReturnE(keyword, expression);
	return statement;
}

AstStatement *ast_initStatementVar (Token identifier, DataType *type)
{
	AstStatement *statement = ast_initStatement(AstStatement_Var);
	statement->as.var = astStatement_initVar(identifier, type);
	return statement;
}

AstStatement *ast_initStatementWhileC (AstExpression *condition, AstStatement *a, Token keyword)
{
	AstStatement *statement = malloc(sizeof(*statement));
	statement->type = AstStatement_WhileC;
	statement->as.whileC = astStatement_initWhileC(condition, a, keyword);
	return statement;
}

AstExpression *ast_initExpressionAccess (AstExpression *e, Token op, Token mToken)
{
	AstExpression *expression = ast_initExpression(AstExpression_Access);
	expression->as.access = astExpression_initAccess(e, op, mToken);
	return expression;
}

AstExpression *ast_initExpressionAssign (AstExpression *a, AstExpression *b, Token operator)
{
	AstExpression *expression = ast_initExpression(AstExpression_Assign);
	expression->as.assign = astExpression_initAssign(a, b, operator);
	return expression;
}

AstExpression *ast_initExpressionBinary (AstExpression *a, AstExpression *b, Token operator)
{
	AstExpression *expression = ast_initExpression(AstExpression_Binary);
	expression->as.binary = astExpression_initBinary(a, b, operator);
	return expression;
}

AstExpression *ast_initExpressionBoolean (bool value)
{
	AstExpression *expression = ast_initExpression(AstExpression_Boolean);
	expression->as.boolean = astExpression_initBoolean(value);
	return expression;
}

AstExpression *ast_initExpressionCall (AstExpression *e, Token lparen, Token rparen, AstArgument *arguments)
{
	AstExpression *expression = ast_initExpression(AstExpression_Call);
	expression->as.call = astExpression_initCall(e, lparen, rparen, arguments);
	return expression;
}

AstExpression *ast_initExpressionNumber (Token value)
{
	AstExpression *expression = ast_initExpression(AstExpression_Number);
	expression->as.number = astExpression_initNumber(value);
	return expression;
}

AstExpression *ast_initExpressionPrefix (Token operator, AstExpression *e)
{
	AstExpression *expression = ast_initExpression(AstExpression_Prefix);
	expression->as.prefix = astExpression_initPrefix(operator, e);
	return expression;
}

AstExpression *ast_initExpressionVar (Token identifier)
{
	AstExpression *expression = ast_initExpression(AstExpression_Var);
	expression->as.var = astExpression_initVar(identifier);
	return expression;
}

AstArgument *ast_initArgument (AstExpression *expression)
{
	AstArgument *argument = malloc(sizeof(*argument));
	argument->expression = expression;
	dll_init(argument);
	return argument;
}

AstParameter *ast_initParameter (Token identifier, DataType *type)
{
	AstParameter *parameter = malloc(sizeof(*parameter));
	parameter->identifier = identifier;
	parameter->type = type;
	dll_init(parameter);
	return parameter;
}

static AstDeclarationFunction *astDeclaration_initFunction (Token keyword, Token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters)
{
	AstDeclarationFunction *function = malloc(sizeof(*function));
	function->keyword = keyword;
	function->identifier = identifier;
	function->body = body;
	DataType *params = NULL;
	for (AstParameter *parameter = parameters; parameter != NULL; parameter = parameter->next) {
		dll_shove(params, parameter->type);
	}
	dll_rewind(params);
	function->dataType = dataType_initFunction(returnType, params);
	function->parameters = parameters;
	return function;
}

static AstDeclarationStructD *astDeclaration_initStructD (Token keyword, Token identifier, AstParameter *members)
{
	int idx = 0;
	AstDeclarationStructD *structD = malloc(sizeof(*structD));
	structD->keyword = keyword;
	structD->identifier = identifier;
	structD->members = members;
	DataTypeMember *mems = NULL;
	for (AstParameter *member = members; member != NULL; member = member->next) {
		DataTypeMember *m = dataType_initMember(member->identifier, member->type, idx);
		idx += dataType_getSize(member->type);
		dll_shove(mems, m);
	}
	dll_rewind(mems);
	structD->dataType = dataType_initStruct(identifier, mems);
	return structD;
}

static AstStatementBlock *astStatement_initBlock (AstStatement *children)
{
	AstStatementBlock *block = malloc(sizeof(*block));
	block->children = children;
	return block;
}

static AstStatementExpr *astStatement_initExpr (AstExpression *expression)
{
	AstStatementExpr *expr = malloc(sizeof(*expr));
	expr->expression = expression;
	return expr;
}

static AstStatementIfE *astStatement_initIfE(AstExpression *condition, AstStatement *a, Token keyword)
{
	AstStatementIfE *ifE = malloc(sizeof(*ifE));
	ifE->condition = condition;
	ifE->a = a;
	ifE->keyword = keyword;
	return ifE;
}

static AstStatementReturnE *astStatement_initReturnE (Token keyword, AstExpression *expression)
{
	AstStatementReturnE *returnE = malloc(sizeof(*returnE));
	returnE->keyword = keyword;
	returnE->expression = expression;
	return returnE;
}

static AstStatementVar *astStatement_initVar (Token identifier, DataType *type)
{
	AstStatementVar *var = malloc(sizeof(*var));
	var->identifier = identifier;
	var->type = type;
	return var;
}

static AstStatementWhileC *astStatement_initWhileC (AstExpression *condition, AstStatement *a, Token keyword)
{
	AstStatementWhileC *whileC = malloc(sizeof(*whileC));
	whileC->condition = condition;
	whileC->a = a;
	whileC->keyword = keyword;
	return whileC;
}

static AstExpressionAccess *astExpression_initAccess (AstExpression *e, Token op, Token mToken)
{
	AstExpressionAccess *access = malloc(sizeof(*access));
	access->e = e;
	access->op = op;
	access->mToken = mToken;
	return access;
}

static AstExpressionAssign *astExpression_initAssign (AstExpression *a, AstExpression *b, Token operator)
{
	AstExpressionAssign *assign = malloc(sizeof(*assign));
	assign->a = a;
	assign->b = b;
	assign->operator = operator;
	return assign;
}

static AstExpressionBinary *astExpression_initBinary (AstExpression *a, AstExpression *b, Token operator)
{
	AstExpressionBinary *binary = malloc(sizeof(*binary));
	binary->a = a;
	binary->b = b;
	binary->operator = operator;
	return binary;
}

static AstExpressionBoolean *astExpression_initBoolean (bool value)
{
	AstExpressionBoolean *boolean = malloc(sizeof(*boolean));
	boolean->value = value;
	return boolean;
}

static AstExpressionCall *astExpression_initCall (AstExpression *e, Token lparen, Token rparen, AstArgument *arguments)
{
	AstExpressionCall *call = malloc(sizeof(*call));
	call->e = e;
	call->lparen = lparen;
	call->rparen = rparen;
	call->arguments = arguments;
	return call;
}

static AstExpressionNumber *astExpression_initNumber (Token value)
{
	AstExpressionNumber *number = malloc(sizeof(*number));
	number->value = value;
	return number;
}

static AstExpressionPrefix *astExpression_initPrefix (Token operator, AstExpression *e)
{
	AstExpressionPrefix *prefix = malloc(sizeof(*prefix));
	prefix->operator = operator;
	prefix->e = e;
	return prefix;
}

static AstExpressionVar *astExpression_initVar (Token identifier)
{
	AstExpressionVar *var = malloc(sizeof(*var));
	var->identifier = identifier;
	return var;
}
