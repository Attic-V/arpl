#include "arpl/ast.h"
#include "arpl/linked_list.h"
#include "arpl/memory.h"

static AstDeclaration *ast_initDeclaration (AstDeclarationType type);
static AstStatement *ast_initStatement (AstStatementType type);
static AstExpression *ast_initExpression (AstExpressionType type);

static AstDeclarationFunction *astDeclaration_initFunction (struct token_token keyword, struct token_token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters);
static AstDeclarationStructD *astDeclaration_initStructD (struct token_token keyword, struct token_token identifier, AstParameter *members);

static AstStatementBlock *astStatement_initBlock (AstStatement *children);
static AstStatementBreakL *astStatement_initBreakL (struct token_token keyword);
static AstStatementContinueL *astStatement_initContinueL (struct token_token keyword);
static AstStatementExpr *astStatement_initExpr (AstExpression *expression);
static AstStatementIfE *astStatement_initIfE (AstExpression *condition, AstStatement *a, AstStatement *b, struct token_token keyword);
static AstStatementInit *astStatement_initInit (struct token_token identifier, DataType *type, AstExpression *expression, struct token_token operator);
static AstStatementReturnE *astStatement_initReturnE (struct token_token keyword, AstExpression *expression);
static AstStatementVar *astStatement_initVar (struct token_token identifier, DataType *type);
static AstStatementWhileC *astStatement_initWhileC (AstExpression *condition, AstStatement *a, struct token_token keyword);

static AstExpressionAccess *astExpression_initAccess (AstExpression *e, struct token_token op, struct token_token mToken);
static AstExpressionAssign *astExpression_initAssign (AstExpression *a, AstExpression *b, struct token_token operator);
static AstExpressionBinary *astExpression_initBinary (AstExpression *a, AstExpression *b, struct token_token operator);
static AstExpressionCall *astExpression_initCall (AstExpression *e, struct token_token lparen, struct token_token rparen, AstArgument *arguments);
static AstExpressionCast *astExpression_initCast (AstExpression *e, struct token_token operator, DataType *to);
static AstExpressionBoolean *astExpression_initBoolean (bool value);
static AstExpressionNumber *astExpression_initNumber (struct token_token value);
static AstExpressionPrefix *astExpression_initPrefix (struct token_token operator, AstExpression *e);
static AstExpressionTernary *astExpression_initTernary (AstExpression *condition, AstExpression *a, AstExpression *b, struct token_token operator);
static AstExpressionVar *astExpression_initVar (struct token_token identifier);

Ast *ast_init (AstRoot *root)
{
	Ast *ast = mem_alloc(sizeof(*ast));
	ast->root = root;
	return ast;
}

AstRoot *ast_initRoot (AstDeclaration *declarations)
{
	AstRoot *root = mem_alloc(sizeof(*root));
	root->declarations = declarations;
	return root;
}

AstDeclaration *ast_initDeclaration (AstDeclarationType type)
{
	AstDeclaration *d = mem_alloc(sizeof(*d));
	d->type = type;
	dll_init(d);
	return d;
}

AstStatement *ast_initStatement (AstStatementType type)
{
	AstStatement *s = mem_alloc(sizeof(*s));
	s->type = type;
	dll_init(s);
	return s;
}

AstExpression *ast_initExpression (AstExpressionType type)
{
	AstExpression *e = mem_alloc(sizeof(*e));
	e->type = type;
	e->dataType = mem_alloc(sizeof(*e->dataType));
	e->modifiable = false;
	return e;
}

AstDeclaration *ast_initDeclarationFunction (struct token_token keyword, struct token_token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters)
{
	AstDeclaration *declaration = ast_initDeclaration(AstDeclaration_Function);
	declaration->as.function = astDeclaration_initFunction(keyword, identifier, body, returnType, parameters);
	return declaration;
}

AstDeclaration *ast_initDeclarationStructD (struct token_token keyword, struct token_token identifier, AstParameter *members)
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

AstStatement *ast_initStatementBreakL (struct token_token keyword)
{
	AstStatement *statement = ast_initStatement(AstStatement_BreakL);
	statement->as.breakL = astStatement_initBreakL(keyword);
	return statement;
}

AstStatement *ast_initStatementContinueL (struct token_token keyword)
{
	AstStatement *statement = ast_initStatement(AstStatement_ContinueL);
	statement->as.continueL = astStatement_initContinueL(keyword);
	return statement;
}

AstStatement *ast_initStatementExpr (AstExpression *expression)
{
	AstStatement *statement = ast_initStatement(AstStatement_Expr);
	statement->as.expr = astStatement_initExpr(expression);
	return statement;
}

AstStatement *ast_initStatementIfE (AstExpression *condition, AstStatement *a, AstStatement *b, struct token_token keyword)
{
	AstStatement *statement = ast_initStatement(AstStatement_IfE);
	statement->as.ifE = astStatement_initIfE(condition, a, b, keyword);
	return statement;
}

AstStatement *ast_initStatementInit (struct token_token identifier, DataType *type, AstExpression *expression, struct token_token operator)
{
	AstStatement *statement = ast_initStatement(AstStatement_Init);
	statement->as.init = astStatement_initInit(identifier, type, expression, operator);
	return statement;
}

AstStatement *ast_initStatementReturnE (struct token_token keyword, AstExpression *expression)
{
	AstStatement *statement = ast_initStatement(AstStatement_ReturnE);
	statement->as.returnE = astStatement_initReturnE(keyword, expression);
	return statement;
}

AstStatement *ast_initStatementVar (struct token_token identifier, DataType *type)
{
	AstStatement *statement = ast_initStatement(AstStatement_Var);
	statement->as.var = astStatement_initVar(identifier, type);
	return statement;
}

AstStatement *ast_initStatementWhileC (AstExpression *condition, AstStatement *a, struct token_token keyword)
{
	AstStatement *statement = mem_alloc(sizeof(*statement));
	statement->type = AstStatement_WhileC;
	statement->as.whileC = astStatement_initWhileC(condition, a, keyword);
	return statement;
}

AstExpression *ast_initExpressionAccess (AstExpression *e, struct token_token op, struct token_token mToken)
{
	AstExpression *expression = ast_initExpression(AstExpression_Access);
	expression->as.access = astExpression_initAccess(e, op, mToken);
	return expression;
}

AstExpression *ast_initExpressionAssign (AstExpression *a, AstExpression *b, struct token_token operator)
{
	AstExpression *expression = ast_initExpression(AstExpression_Assign);
	expression->as.assign = astExpression_initAssign(a, b, operator);
	return expression;
}

AstExpression *ast_initExpressionBinary (AstExpression *a, AstExpression *b, struct token_token operator)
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

AstExpression *ast_initExpressionCall (AstExpression *e, struct token_token lparen, struct token_token rparen, AstArgument *arguments)
{
	AstExpression *expression = ast_initExpression(AstExpression_Call);
	expression->as.call = astExpression_initCall(e, lparen, rparen, arguments);
	return expression;
}

AstExpression *ast_initExpressionCast (AstExpression *e, struct token_token operator, DataType *to)
{
	AstExpression *expression = ast_initExpression(AstExpression_Cast);
	expression->as.cast = astExpression_initCast(e, operator, to);
	return expression;
}

AstExpression *ast_initExpressionNumber (struct token_token value)
{
	AstExpression *expression = ast_initExpression(AstExpression_Number);
	expression->as.number = astExpression_initNumber(value);
	return expression;
}

AstExpression *ast_initExpressionPrefix (struct token_token operator, AstExpression *e)
{
	AstExpression *expression = ast_initExpression(AstExpression_Prefix);
	expression->as.prefix = astExpression_initPrefix(operator, e);
	return expression;
}

AstExpression *ast_initExpressionTernary (AstExpression *condition, AstExpression *a, AstExpression *b, struct token_token operator)
{
	AstExpression *expression = ast_initExpression(AstExpression_Ternary);
	expression->as.ternary = astExpression_initTernary(condition, a, b, operator);
	return expression;
}

AstExpression *ast_initExpressionVar (struct token_token identifier)
{
	AstExpression *expression = ast_initExpression(AstExpression_Var);
	expression->as.var = astExpression_initVar(identifier);
	return expression;
}

AstArgument *ast_initArgument (AstExpression *expression)
{
	AstArgument *argument = mem_alloc(sizeof(*argument));
	argument->expression = expression;
	dll_init(argument);
	return argument;
}

AstParameter *ast_initParameter (struct token_token identifier, DataType *type)
{
	AstParameter *parameter = mem_alloc(sizeof(*parameter));
	parameter->identifier = identifier;
	parameter->type = type;
	dll_init(parameter);
	return parameter;
}

static AstDeclarationFunction *astDeclaration_initFunction (struct token_token keyword, struct token_token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters)
{
	AstDeclarationFunction *function = mem_alloc(sizeof(*function));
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

static AstDeclarationStructD *astDeclaration_initStructD (struct token_token keyword, struct token_token identifier, AstParameter *members)
{
	int idx = 0;
	AstDeclarationStructD *structD = mem_alloc(sizeof(*structD));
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
	AstStatementBlock *block = mem_alloc(sizeof(*block));
	block->children = children;
	return block;
}

static AstStatementBreakL *astStatement_initBreakL (struct token_token keyword)
{
	AstStatementBreakL *breakL = mem_alloc(sizeof(*breakL));
	breakL->keyword = keyword;
	return breakL;
}

static AstStatementContinueL *astStatement_initContinueL (struct token_token keyword)
{
	AstStatementContinueL *continueL = mem_alloc(sizeof(*continueL));
	continueL->keyword = keyword;
	return continueL;
}

static AstStatementExpr *astStatement_initExpr (AstExpression *expression)
{
	AstStatementExpr *expr = mem_alloc(sizeof(*expr));
	expr->expression = expression;
	return expr;
}

static AstStatementIfE *astStatement_initIfE (AstExpression *condition, AstStatement *a, AstStatement *b, struct token_token keyword)
{
	AstStatementIfE *ifE = mem_alloc(sizeof(*ifE));
	ifE->condition = condition;
	ifE->a = a;
	ifE->b = b;
	ifE->keyword = keyword;
	return ifE;
}

static AstStatementInit *astStatement_initInit (struct token_token identifier, DataType *type, AstExpression *expression, struct token_token operator)
{
	AstStatementInit *init = mem_alloc(sizeof(*init));
	init->identifier = identifier;
	init->type = type;
	init->expression = expression;
	init->operator = operator;
	return init;
}

static AstStatementReturnE *astStatement_initReturnE (struct token_token keyword, AstExpression *expression)
{
	AstStatementReturnE *returnE = mem_alloc(sizeof(*returnE));
	returnE->keyword = keyword;
	returnE->expression = expression;
	return returnE;
}

static AstStatementVar *astStatement_initVar (struct token_token identifier, DataType *type)
{
	AstStatementVar *var = mem_alloc(sizeof(*var));
	var->identifier = identifier;
	var->type = type;
	return var;
}

static AstStatementWhileC *astStatement_initWhileC (AstExpression *condition, AstStatement *a, struct token_token keyword)
{
	AstStatementWhileC *whileC = mem_alloc(sizeof(*whileC));
	whileC->condition = condition;
	whileC->a = a;
	whileC->keyword = keyword;
	return whileC;
}

static AstExpressionAccess *astExpression_initAccess (AstExpression *e, struct token_token op, struct token_token mToken)
{
	AstExpressionAccess *access = mem_alloc(sizeof(*access));
	access->e = e;
	access->op = op;
	access->mToken = mToken;
	return access;
}

static AstExpressionAssign *astExpression_initAssign (AstExpression *a, AstExpression *b, struct token_token operator)
{
	AstExpressionAssign *assign = mem_alloc(sizeof(*assign));
	assign->a = a;
	assign->b = b;
	assign->operator = operator;
	return assign;
}

static AstExpressionBinary *astExpression_initBinary (AstExpression *a, AstExpression *b, struct token_token operator)
{
	AstExpressionBinary *binary = mem_alloc(sizeof(*binary));
	binary->a = a;
	binary->b = b;
	binary->operator = operator;
	return binary;
}

static AstExpressionBoolean *astExpression_initBoolean (bool value)
{
	AstExpressionBoolean *boolean = mem_alloc(sizeof(*boolean));
	boolean->value = value;
	return boolean;
}

static AstExpressionCall *astExpression_initCall (AstExpression *e, struct token_token lparen, struct token_token rparen, AstArgument *arguments)
{
	AstExpressionCall *call = mem_alloc(sizeof(*call));
	call->e = e;
	call->lparen = lparen;
	call->rparen = rparen;
	call->arguments = arguments;
	return call;
}

static AstExpressionCast *astExpression_initCast (AstExpression *e, struct token_token operator, DataType *to)
{
	AstExpressionCast *cast = mem_alloc(sizeof(*cast));
	cast->e = e;
	cast->operator = operator;
	cast->to = to;
	return cast;
}

static AstExpressionNumber *astExpression_initNumber (struct token_token value)
{
	AstExpressionNumber *number = mem_alloc(sizeof(*number));
	number->value = value;
	return number;
}

static AstExpressionPrefix *astExpression_initPrefix (struct token_token operator, AstExpression *e)
{
	AstExpressionPrefix *prefix = mem_alloc(sizeof(*prefix));
	prefix->operator = operator;
	prefix->e = e;
	return prefix;
}

static AstExpressionTernary *astExpression_initTernary (AstExpression *condition, AstExpression *a, AstExpression *b, struct token_token operator)
{
	AstExpressionTernary *ternary = mem_alloc(sizeof(*ternary));
	ternary->condition = condition;
	ternary->a = a;
	ternary->b = b;
	ternary->operator = operator;
	return ternary;
}

static AstExpressionVar *astExpression_initVar (struct token_token identifier)
{
	AstExpressionVar *var = mem_alloc(sizeof(*var));
	var->identifier = identifier;
	return var;
}
