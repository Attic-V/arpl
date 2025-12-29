#include "cst.h"

Test (cst, WHEN_CstIsCopied_THEN_CopyIsDifferent)
{
	struct token_token *token = token_createNumber(10);

	cst_Cst cst = cst_createNumberLiteral(token);
	cst_Cst cpy = cst_copy(cst);

	cr_assert(cst != cpy, "Expected original and copy to be different.");

	cst_destroy(cst);
	cst_destroy(cpy);
}
