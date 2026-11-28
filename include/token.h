#ifndef token_h
#define token_h

#include <stdbool.h>
#include <stddef.h>

typedef enum {
	TT_And,
	TT_And_And,
	TT_Bang,
	TT_Bool,
	TT_Comma,
	TT_Dot,
	TT_EOF,
	TT_Equal,
	TT_Equal_Equal,
	TT_False,
	TT_Fn,
	TT_Identifier,
	TT_If,
	TT_LBrace,
	TT_Less,
	TT_LParen,
	TT_Minus,
	TT_Number,
	TT_Pipe_Pipe,
	TT_Plus,
	TT_RBrace,
	TT_Return,
	TT_RParen,
	TT_Semicolon,
	TT_Star,
	TT_Struct,
	TT_True,
	TT_U64,
	TT_Var,
	TT_While,
} TokenType;

typedef struct {
	int line;
	char *lexeme;
	int length;
	TokenType type;
} Token;

bool token_equal (Token a, Token b);

#endif
