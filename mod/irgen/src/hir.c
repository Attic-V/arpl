#include <stdlib.h>

#include "ast.h"

static struct hir_hir *convert (struct ast_ast *ast)
{
	if (ast_isNumber(ast)) {
		return hir_createNumber(ast_getNumberValue(ast));
	}

	abort();
}

struct hir_hir *irgen_getHir (struct irgen_gen *gen)
{
	if (!gen->hir) {
		struct ast_ast *ast = parser_getAst(gen->parser);
		gen->hir = convert(ast);
		ast_destroy(ast);
	}

	return hir_copy(gen->hir);
}
