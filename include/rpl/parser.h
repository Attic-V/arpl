#ifndef rpl_PARSER_H
#define rpl_PARSER_H

#include "ast.h"
#include "token.h"

Ast *parse (struct token_token *tokens);

#endif
