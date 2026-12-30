#ifndef token_h
#define token_h

enum token_type {
	token_eof,
	token_identifier,
	token_fn,
	token_lparen,
	token_rparen,
	token_lbrace,
	token_plus,
	token_rbrace,
	token_return,
	token_ulong,
	token_semicolon,
	token_number,
	token_true,
	token_false,
	token_star,
	token_while,
	token_pipe_pipe,
	token_and_and,
	token_if,
	token_else,
	token_var,
	token_comma,
};

struct token {
	enum token_type type;
	char *lexeme;
	int len;
	int line;
};

struct token new_token(enum token_type type, char *lexeme, int len, int line);

char *get_token_type_str(enum token_type type);

#endif
