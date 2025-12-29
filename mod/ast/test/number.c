#include "ast.h"

Test (number, WHEN_NumberIsCreated_THEN_NumberIsReturned)
{
	ast_Ast ast = ast_createNumber(6);
	cr_assert(ast != NULL, "Expected AST not to be NULL.");
	ast_destroy(ast);
}

Test (number, WHEN_GetValueIsCalled_THEN_ValueIsReturned)
{
	int value = 7;
	ast_Ast ast = ast_createNumber(value);
	cr_expect(value == ast_getNumberValue(ast),
		"Expected values to match.");
	ast_destroy(ast);
}

Test (number, WHEN_NumberIsCreated_THEN_AstIsNumber)
{
	ast_Ast ast = ast_createNumber(8);
	cr_expect(ast_isNumber(ast), "Expected AST to be a number.");
	ast_destroy(ast);
}
