#ifndef PARSER_INTERNAL_H
#define PARSER_INTERNAL_H

#include "parser.h"

struct parser_parser {
	struct scanner_scanner *scanner;
	struct cst_cst *cst;
};

#endif

