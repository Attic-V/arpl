#ifndef PARSER_INTERNAL_H
#define PARSER_INTERNAL_H

#include "parser.h"

struct parser_parser {
	struct scanner_scanner *scanner;
	struct ast_ast *ast;
};

#endif

