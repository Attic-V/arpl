#include "ast.h"

Test (ast, WHEN_CopyIsMade_THEN_CopyIsDifferent)
{
	ast_Ast ast = ast_createNumber(4);
	ast_Ast copy = ast_copy(ast);
	cr_assert(ast != copy, "Expected copy to be different from original.");
	ast_destroy(ast);
	ast_destroy(copy);
}
