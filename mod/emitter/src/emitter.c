void emitter_destroy (struct emitter_emitter *emitter)
{
	emitter->vtable->destroy(emitter);
}

void emitter_attach (struct emitter_emitter *emitter, struct irgen_gen *gen)
{
	emitter->gen = gen;
}

void emitter_detach (struct emitter_emitter *emitter)
{
	emitter->gen = NULL;
}

void emitter_target (struct emitter_emitter *emitter, FILE *stream)
{
	emitter->target = stream;
}

void emitter_emit (struct emitter_emitter *emitter)
{
	emitter->vtable->emit(emitter);
}
