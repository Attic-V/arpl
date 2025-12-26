#include "internal.h"

#include "cst.h"

static struct cst_cst *getNumberLiteral (struct parser_parser *parser)
{
	struct token_token *token = scanner_getToken(parser->scanner);

	if (!token_isNumber(token)) {
		return cst_createUnexpectedToken(token);
	}

	return cst_createNumberLiteral(token);
}

struct cst_cst *parser_getCst (struct parser_parser *parser)
{
	if (!parser->cst) {
		parser->cst = getNumberLiteral(parser);
	}

	return cst_copy(parser->cst);
}
