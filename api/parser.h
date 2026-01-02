#ifndef PARSER_H
#define PARSER_H

#include "arena.h"
#include "scanner.h"

typedef struct parser_parser *parser_Parser;

parser_Parser parser_create (scanner_Scanner scanner);
void parser_destroy (parser_Parser parser);

struct ast_ast *parser_getAst (parser_Parser parser, arena_Arena arena);

#endif
