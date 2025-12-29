#include "hir.h"

Test (number, WHEN_NumberIsCreated_THEN_NumberIsNotNull)
{
	hir_Hir hir = hir_createNumber(13);
	cr_assert(hir != NULL, "Expected HIR not to be NULL.");
	hir_destroy(hir);
}

Test (number, WHEN_NumberIsCreated_THEN_TypeIsNumber)
{
	hir_Hir hir = hir_createNumber(14);
	cr_expect(hir_isNumber(hir), "Expected HIR to be a number.");
	hir_destroy(hir);
}
