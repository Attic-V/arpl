#ifndef rpl_PARSER_H
#define rpl_PARSER_H

#include <arena/arena.h>

#include "ast.h"
#include "token.h"

struct ast_ast *parser_parse (struct token_token *tokens, Arena astArena);

#endif
