#include "irgen.h"

Test (irgen, WHEN_GeneratorIsCreated_THEN_GeneratorIsNotNull)
{
	irgen_Gen gen = irgen_create();
	cr_assert(gen != NULL, "Expected generator not to be null.");
	irgen_destroy(gen);
}
