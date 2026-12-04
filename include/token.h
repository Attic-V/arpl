#ifndef token_h
#define token_h

enum token_type {
	token_eof,
	token_identifier,
	token_fn,
};

struct token {
	enum token_type type;
	char *lexeme;
	int len;
};

char *get_token_type_str(enum token_type type);

#endif
