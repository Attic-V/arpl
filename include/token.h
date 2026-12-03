#ifndef token_h
#define token_h

enum token_type {
	token_eof,
};

struct token {
	enum token_type type;
};

void print_token(struct token token);

#endif
