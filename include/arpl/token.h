#ifndef arpl_TOKEN_H
#define arpl_TOKEN_H

#include <stdbool.h>

enum token_type {
	token_and,
	token_andAnd,
	token_bang,
	token_bangEqual,
	token_bool,
	token_break,
	token_caret,
	token_colon,
	token_comma,
	token_continue,
	token_dot,
	token_dotDot,
	token_else,
	token_eof,
	token_equal,
	token_equalEqual,
	token_false,
	token_fn,
	token_greaterGreater,
	token_i16,
	token_i32,
	token_i64,
	token_i8,
	token_identifier,
	token_if,
	token_lbrace,
	token_lbracket,
	token_less,
	token_lessEqual,
	token_lessLess,
	token_lparen,
	token_minus,
	token_minusEqual,
	token_minusGreater,
	token_number,
	token_pipe,
	token_pipePipe,
	token_plus,
	token_plusEqual,
	token_question,
	token_rbrace,
	token_rbracket,
	token_return,
	token_rparen,
	token_semicolon,
	token_star,
	token_starEqual,
	token_struct,
	token_tilde,
	token_true,
	token_u16,
	token_u32,
	token_u64,
	token_u8,
	token_var,
	token_while,
};

struct token_token {
	int line;
	char *lexeme;
	int length;
	enum token_type type;
};

bool token_areEqual (struct token_token a, struct token_token b);

#endif
