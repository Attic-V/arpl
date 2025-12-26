#include "internal.h"

void token_destroy (struct token_token *token)
{
	token->vtable->destroy(token);
}
