#include "internal.h"

#include <stdio.h>
#include <stdlib.h>

struct parser_parser *parser_create (void)
{
	struct parser_parser *parser = malloc(sizeof(struct parser_parser));
	parser->scanner = NULL;
	return parser;
}

void parser_destroy (struct parser_parser *parser)
{
	free(parser);
}

void parser_attach (struct parser_parser *parser, struct scanner_scanner *scanner)
{
	parser->scanner = scanner;
}

void parser_detach (struct parser_parser *parser)
{
	parser->scanner = NULL;
}

struct ast_ast parser_getAst (struct parser_parser *parser)
{
	struct token_token token = scanner_getToken(parser->scanner);
	switch (token.type) {
	case token_type_newline:
		return parser_getAst(parser);
	case token_type_number:
		return (struct ast_ast){
			.type = ast_type_expression,
			.as.expression = {
				.type = ast_expressionType_number,
				.as.number.value = token.as.number.value,
			},
		};
	case token_type_unexpected:
		return (struct ast_ast){
			.type = ast_type_other,
			.as.other = {
				.type = ast_otherType_unexpected,
				.as.unexpected.c = token.as.unexpected.c,
			},
		};
	case token_type_eof:
		return (struct ast_ast){
			.type = ast_type_other,
			.as.other = {
				.type = ast_otherType_empty,
			},
		};
	}
	return (struct ast_ast){0};
}

