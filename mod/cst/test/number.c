#include "cst.h"

Test (number, WHEN_NumberLiteralIsCreated_THEN_NumberLiteralIsNotNull)
{
	struct token_token *token = token_createNumber(9);

	cst_Cst cst = cst_createNumberLiteral(token);
	cr_assert(cst != NULL, "Expected number literal CST not to be NULL.");

	cst_destroy(cst);
}

Test (number, WHEN_NumberLiteralIsCreated_THEN_CstIsNumberLiteral)
{
	struct token_token *token = token_createNumber(11);

	cst_Cst cst = cst_createNumberLiteral(token);
	cr_expect(cst_isNumberLiteral(cst),
		"Expected CST to be a number literal.");

	cst_destroy(cst);
}

Test (number, WHEN_NumberValueIsGotten_THEN_NumberValueIsReturned)
{
	int value = 12;
	struct token_token *token = token_createNumber(value);

	cst_Cst cst = cst_createNumberLiteral(token);
	cr_expect(value == cst_getNumberLiteralValue(cst),
		"Expected values to match.");

	cst_destroy(cst);
}
