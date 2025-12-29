#include "emitter.h"

Test (c_emitter, WHEN_CEmitterIsCreated_THEN_CEmitterIsNotNull)
{
	emitter_Emitter emitter = emitter_createCEmitter();
	cr_assert(emitter != NULL, "Expected emitter not to be null.");
	emitter_destroy(emitter);
}
