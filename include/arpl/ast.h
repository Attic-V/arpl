#ifndef arpl_AST_H
#define arpl_AST_H

#include <stdbool.h>

#include "data_type.h"
#include "scope.h"
#include "table.h"
#include "token.h"

typedef struct AstExpression AstExpression;

typedef struct {
	AstExpression *e;
	struct token_token op;
	struct token_token mToken;
	DataType *mDataType;
} AstExpressionAccess;

typedef struct {
	AstExpression *a;
	AstExpression *b;
	struct token_token operator;
} AstExpressionAssign;

typedef struct {
	AstExpression *a;
	AstExpression *b;
	struct token_token operator;
} AstExpressionBinary;

typedef struct {
	bool value;
} AstExpressionBoolean;

typedef struct AstArgument AstArgument;

struct AstArgument {
	AstExpression *expression;
	AstArgument *next;
	AstArgument *previous;
};

typedef struct {
	AstExpression *e;
	struct token_token lparen;
	struct token_token rparen;
	AstArgument *arguments;
} AstExpressionCall;

typedef struct {
	AstExpression *e;
	struct token_token operator;
	DataType *to;
} AstExpressionCast;

typedef struct {
	struct token_token value;
} AstExpressionNumber;

typedef struct {
	struct token_token operator;
	AstExpression *e;
} AstExpressionPrefix;

typedef struct {
	AstExpression *condition;
	AstExpression *a;
	AstExpression *b;
	struct token_token operator;
} AstExpressionTernary;

typedef struct {
	struct token_token identifier;
} AstExpressionVar;

typedef enum {
	AstExpression_Access,
	AstExpression_Assign,
	AstExpression_Binary,
	AstExpression_Boolean,
	AstExpression_Call,
	AstExpression_Cast,
	AstExpression_Number,
	AstExpression_Prefix,
	AstExpression_Ternary,
	AstExpression_Var,
} AstExpressionType;

struct AstExpression {
	AstExpressionType type;
	union {
		AstExpressionAccess *access;
		AstExpressionAssign *assign;
		AstExpressionBinary *binary;
		AstExpressionBoolean *boolean;
		AstExpressionCall *call;
		AstExpressionCast *cast;
		AstExpressionNumber *number;
		AstExpressionPrefix *prefix;
		AstExpressionTernary *ternary;
		AstExpressionVar *var;
	} as;
	DataType *dataType;
	bool modifiable;
};

typedef struct AstStatement AstStatement;

typedef struct {
	AstStatement *children;
	Scope *scope;
} AstStatementBlock;

typedef struct {
	struct token_token keyword;
} AstStatementBreakL;

typedef struct {
	struct token_token keyword;
} AstStatementContinueL;

typedef struct {
	AstExpression *expression;
} AstStatementExpr;

typedef struct {
	AstExpression *condition;
	AstStatement *a;
	AstStatement *b;
	struct token_token keyword;
} AstStatementIfE;

typedef struct {
	struct token_token identifier;
	DataType *type;
	AstExpression *expression;
	struct token_token operator;
} AstStatementInit;

typedef struct {
	struct token_token keyword;
	AstExpression *expression;
} AstStatementReturnE;

typedef struct {
	struct token_token identifier;
	DataType *type;
} AstStatementVar;

typedef struct {
	AstExpression *condition;
	AstStatement *a;
	struct token_token keyword;
} AstStatementWhileC;

typedef enum {
	AstStatement_Block,
	AstStatement_BreakL,
	AstStatement_ContinueL,
	AstStatement_Expr,
	AstStatement_IfE,
	AstStatement_Init,
	AstStatement_ReturnE,
	AstStatement_Var,
	AstStatement_WhileC,
} AstStatementType;

struct AstStatement {
	AstStatementType type;
	union {
		AstStatementBlock *block;
		AstStatementBreakL *breakL;
		AstStatementContinueL *continueL;
		AstStatementExpr *expr;
		AstStatementIfE *ifE;
		AstStatementInit *init;
		AstStatementReturnE *returnE;
		AstStatementVar *var;
		AstStatementWhileC *whileC;
	} as;
	AstStatement* next;
	AstStatement* previous;
};

typedef struct AstDeclaration AstDeclaration;

typedef struct AstParameter AstParameter;

struct AstParameter {
	struct token_token identifier;
	DataType *type;
	AstParameter *next;
	AstParameter *previous;
};

typedef struct {
	struct token_token keyword;
	struct token_token identifier;
	AstStatement *body;
	DataType *dataType;
	AstParameter *parameters;
	Scope *scope;
} AstDeclarationFunction;

typedef struct {
	struct token_token keyword;
	struct token_token identifier;
	AstParameter *members;
	DataType *dataType;
	Scope *scope;
} AstDeclarationStructD;

typedef enum {
	AstDeclaration_Function,
	AstDeclaration_StructD,
} AstDeclarationType;

struct AstDeclaration {
	AstDeclarationType type;
	union {
		AstDeclarationFunction *function;
		AstDeclarationStructD *structD;
	} as;
	AstDeclaration *next;
	AstDeclaration *previous;
};

typedef struct {
	AstDeclaration *declarations;
	Scope *scope;
} AstRoot;

typedef struct {
	AstRoot *root;
} Ast;

Ast *ast_init (AstRoot *root);
AstRoot *ast_initRoot (AstDeclaration *declarations);

AstDeclaration *ast_initDeclarationFunction (struct token_token keyword, struct token_token identifier, AstStatement *body, DataType *returnType, AstParameter *parameters);
AstDeclaration *ast_initDeclarationStructD (struct token_token keyword, struct token_token identifier, AstParameter *members);

AstStatement *ast_initStatementBlock (AstStatement *children);
AstStatement *ast_initStatementBreakL (struct token_token keyword);
AstStatement *ast_initStatementCaseL (AstExpression *e, AstStatement *body, struct token_token keyword);
AstStatement *ast_initStatementContinueL (struct token_token keyword);
AstStatement *ast_initStatementExpr (AstExpression *expression);
AstStatement *ast_initStatementForI (AstStatement *init, AstExpression* condition, AstExpression *update, AstStatement *body, struct token_token keyword);
AstStatement *ast_initStatementIfE (AstExpression *condition, AstStatement *a, AstStatement *b, struct token_token keyord);
AstStatement *ast_initStatementInit (struct token_token identifier, DataType *type, AstExpression *expression, struct token_token operator);
AstStatement *ast_initStatementReturnE (struct token_token keyword, AstExpression *expression);
AstStatement *ast_initStatementSwitchC (AstExpression *e, AstStatement *body);
AstStatement *ast_initStatementVar (struct token_token identifier, DataType *type);
AstStatement *ast_initStatementWhileC (AstExpression *condition, AstStatement* a, struct token_token keyword);

AstExpression *ast_initExpressionAccess (AstExpression *e, struct token_token op, struct token_token mToken);
AstExpression *ast_initExpressionAssign (AstExpression *a, AstExpression *b, struct token_token operator);
AstExpression *ast_initExpressionBinary (AstExpression *a, AstExpression *b, struct token_token operator);
AstExpression *ast_initExpressionBoolean (bool value);
AstExpression *ast_initExpressionCall (AstExpression *e, struct token_token lparen, struct token_token rparen, AstArgument *arguments);
AstExpression *ast_initExpressionCast (AstExpression *e, struct token_token operator, DataType *to);
AstExpression *ast_initExpressionNumber (struct token_token value);
AstExpression *ast_initExpressionPrefix (struct token_token operator, AstExpression *e);
AstExpression *ast_initExpressionTernary (AstExpression *condition, AstExpression *a, AstExpression *b, struct token_token operator);
AstExpression *ast_initExpressionVar (struct token_token identifier);

AstArgument *ast_initArgument (AstExpression *expression);
AstParameter *ast_initParameter (struct token_token identifier, DataType *type);

#endif
