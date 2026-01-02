#include "scanner.h"
#include "token.h"

int main (int argc, char **argv)
{
	(void)argc;

	char *path = argv[1];
	scanner_Scanner scanner = scanner_create(path);

	for (;;) {
		struct token_token token = scanner_getToken(scanner);
		token_display(token);
		if (token.type == token_Eof) break;
	}

	scanner_destroy(scanner);
	return 0;
}
