#ifndef arpl_PARSER_H
#define arpl_PARSER_H

#include "ast.h"
#include "token.h"

Ast *parse (struct token_token *tokens);

#endif
