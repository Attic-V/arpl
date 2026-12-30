#include <stdio.h>
#include <stdlib.h>

#include "token.h"

struct token new_token(enum token_type type, char *lexeme, int len, int line)
{
	return (struct token){
		.type = type,
		.lexeme = lexeme,
		.len = len,
		.line = line,
	};
}

char *get_token_type_str(enum token_type type)
{
	switch (type) {
	case token_eof: return "eof";
	case token_identifier: return "identifier";
	case token_fn: return "fn";
	case token_lparen: return "lparen";
	case token_rparen: return "rparen";
	case token_lbrace: return "lbrace";
	case token_rbrace: return "rbrace";
	case token_return: return "return";
	case token_ulong: return "ulong";
	case token_semicolon: return "semicolon";
	case token_number: return "number";
	case token_plus: return "plus";
	case token_true: return "true";
	case token_false: return "false";
	case token_star: return "star";
	case token_while: return "while";
	case token_pipe_pipe: return "pipe_pipe";
	case token_and_and: return "and_and";
	case token_if: return "if";
	case token_else: return "else";
	case token_var: return "var";
	case token_comma: return "comma";
	}

	abort();
}
