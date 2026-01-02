#include "token.h"

struct token_token token_create (enum token_type type, char *lexeme, int length)
{
	return (struct token_token){
		.type = type,
		.lexeme = lexeme,
		.length = length,
	};
}
