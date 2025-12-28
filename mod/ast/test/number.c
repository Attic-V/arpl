#include <criterion/criterion.h>

#include "ast.h"

Test(ast, WHEN_copyIsCalled_THEN_newPointerIsReturned) {
	struct ast_ast *ast = ast_createNumber(4);
	struct ast_ast *copy = ast_copy(ast);
	cr_expect(ast != copy, "expected copy to return a different pointer");
	ast_destroy(ast);
	ast_destroy(copy);
}
