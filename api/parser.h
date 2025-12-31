#ifndef PARSER_API_H
#define PARSER_API_H

#include "scanner.h"

typedef struct parser_parser *parser_Parser;

parser_Parser parser_create (void);

void parser_destroy (parser_Parser parser);

void parser_attach (parser_Parser parser, struct scanner_scanner *scanner);

void parser_detach (parser_Parser parser);

struct ast_ast *parser_getAst (parser_Parser parser);

#endif
