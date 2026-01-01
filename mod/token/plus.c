#include "token.h"
#include "token_internal.h"

#include <stdlib.h>
#include <string.h>

struct plus {
	struct token_token base;
};

static token_Token copy (token_Token self)
{
	(void)self;
	return token_createPlus();
}

static void destroy (token_Token self)
{
	free(self);
}

static char *format (token_Token self)
{
	(void)self;
	return strdup("token-plus");
}

static struct vtable vtable = {
	.copy = copy,
	.destroy = destroy,
	.format = format,
};

token_Token token_createPlus (void)
{
	struct plus *this = malloc(sizeof(struct plus));
	this->base.vtable = &vtable;
	return (token_Token)this;
}

bool token_isPlus (token_Token token)
{
	return token->vtable == &vtable;
}
