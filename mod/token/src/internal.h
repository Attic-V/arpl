#ifndef TOKEN_INTERNAL_H
#define TOKEN_INTERNAL_H

#include "token.h"

struct vtable {
	struct token_token *(*copy)(struct token_token *self);
	void (*destroy)(struct token_token *self);
	char *(*format)(struct token_token *self);
};

struct token_token {
	struct vtable *vtable;
};

#endif
