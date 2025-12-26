#include "internal.h"

void token_destroy (struct token_token *token)
{
	token->vtable->destroy(token);
}

char *token_format (struct token_token *token)
{
	return token->vtable->format(token);
}
