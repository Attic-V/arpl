#include "parser.h"
#include "parser_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"

static ast_Ast getNumber (parser_Parser parser)
{
	token_Token token = scanner_getToken(parser->scanner);

	if (token_isNumber(token)) {
		return ast_createNumber(token_getNumberValue(token));
	}

	char *format = token_format(token);
	fprintf(stderr, "Unexpected token: %s\n", format);
	free(format);
	return NULL;
}

ast_Ast parser_getAst (parser_Parser parser)
{
	if (!parser->ast) {
		parser->ast = getNumber(parser);
	}

	return ast_copy(parser->ast);
}
