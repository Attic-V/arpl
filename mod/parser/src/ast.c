#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "cst.h"

static struct ast_ast *convert (struct cst_cst *cst)
{
	if (cst_isNumberLiteral(cst)) {
		return ast_createNumber(cst_getNumberLiteralValue(cst));
	}

	if (cst_isUnexpectedToken(cst)) {
		char *format = cst_format(cst);
		fprintf(stderr, "%s\n", format);
		free(format);
		return ast_createDud();
	}

	abort();
}

struct ast_ast *parser_getAst (struct parser_parser *parser)
{
	if (!parser->ast) {
		struct cst_cst *cst = parser_getCst(parser);
		parser->ast = convert(cst);
		cst_destroy(cst);
	}

	return ast_copy(parser->ast);
}
