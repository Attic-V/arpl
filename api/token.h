#ifndef TOKEN_H
#define TOKEN_H

enum token_type {
	token_Eof,
	token_Number,
	token_Plus,
	token_Minus,
	token_Star,
	token_LParen,
	token_RParen,
	token_Semicolon,
};

struct token_token {
	enum token_type type;
	char *lexeme;
	int length;
	int row;
	int col;
};

char *token_getTypeLabel (enum token_type type);
void token_display (struct token_token token);

#endif
