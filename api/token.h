#ifndef TOKEN_H
#define TOKEN_H

enum token_type {
	token_Eof,
	token_Number,
	token_Plus,
};

struct token_token {
	enum token_type type;
	char *lexeme;
	int length;
};

struct token_token token_create (
	enum token_type type, char *lexeme, int length
);

#endif
