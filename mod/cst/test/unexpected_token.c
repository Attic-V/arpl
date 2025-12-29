#include "cst.h"

Test (unexpected_token, WHEN_CstIsCreated_THEN_CstIsNotNull)
{
	struct token_token *token = token_createUnexpected('a');

	cst_Cst cst = cst_createUnexpectedToken(token);
	cr_assert(cst != NULL, "Expected CST not to be NULL.");

	cst_destroy(cst);
}

Test (unexpected_token,
	WHEN_UnexpectedTokenCstIsCreated_THEN_CstIsUnexpectedTokenCst
)
{
	struct token_token *token = token_createUnexpected('b');

	cst_Cst cst = cst_createUnexpectedToken(token);
	cr_expect(cst_isUnexpectedToken(cst),
		"Expected cst to be unexpected token.");

	cst_destroy(cst);
}
