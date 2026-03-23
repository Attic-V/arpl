#include <stdio.h>
#include <stdlib.h>

#include "rpl/ast.h"
#include "rpl/data.h"
#include "rpl/file.h"
#include "rpl/ir_gen.h"
#include "rpl/memory.h"
#include "rpl/parser.h"
#include "rpl/scanner.h"
#include "rpl/semantic.h"
#include "rpl/token.h"
#include "rpl/x86_gen.h"

int main (int argc, char **argv)
{
	if (argc != 2) {
		printf("usage: %s <path>\n", argv[0]);
		return 1;
	}

	char *path = argv[1];

	char *source = file_getContents(path);
	struct token_token *tokens = scanner_scan(source);

	Ast *ast = parse(tokens);
	analyze(ast);
	Ir *ir = gen_ir(ast);
	gen_x86(ir);

	free(source);
	free(tokens);

	mem_free();

	system("nasm -felf64 out.s -oout.o");
	system("ld out.o -oout");

	return 0;
}
