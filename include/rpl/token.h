#ifndef rpl_TOKEN_H
#define rpl_TOKEN_H

#include <stdbool.h>

enum token_type {
	token_and,
	token_andAnd,
	token_asperand,
	token_bang,
	token_bool,
	token_char,
	token_character,
	token_colon,
	token_colonColon,
	token_comma,
	token_dot,
	token_else,
	token_enum,
	token_eof,
	token_equal,
	token_equalEqual,
	token_export,
	token_false,
	token_fn,
	token_greater,
	token_hash,
	token_identifier,
	token_if,
	token_import,
	token_lbrace,
	token_lbracket,
	token_less,
	token_lparen,
	token_minus,
	token_namespace,
	token_number,
	token_package,
	token_pipePipe,
	token_plus,
	token_rbrace,
	token_rbracket,
	token_record,
	token_return,
	token_rparen,
	token_semicolon,
	token_star,
	token_string,
	token_struct,
	token_true,
	token_ulong,
	token_unit,
	token_while
};

struct token_token {
	int line;
	char *lexeme;
	int length;
	enum token_type type;
};

bool token_areEqual (struct token_token a, struct token_token b);

#endif
