#include <stdlib.h>

struct cEmitter {
	struct emitter_emitter base;
};

static void destroy (struct emitter_emitter *self)
{
	free(self);
}

static void emitSsa (struct ssa_ssa *ssa, FILE *stream)
{
	if (ssa_isNumber(ssa)) {
		int value = ssa_getNumberValue(ssa);

		fputs("int main () {\n", stream);
		fprintf(stream, "return %d;\n", value);
		fputs("}\n", stream);

		return;
	}

	abort();
}

static void emit (struct emitter_emitter *self)
{
	struct ssa_ssa *ssa = irgen_getSsa(self->gen);
	emitSsa(ssa, self->target);
	ssa_destroy(ssa);
}

static struct vtable vtable = {
	.destroy = destroy,
	.emit = emit,
};

struct emitter_emitter *emitter_createCEmitter (void)
{
	struct cEmitter *this = malloc(sizeof(struct cEmitter));
	this->base.vtable = &vtable;
	return (struct emitter_emitter *)this;
}
