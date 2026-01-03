#ifndef SCANNER_H
#define SCANNER_H

#include "token.h"

typedef struct scanner_scanner *scanner_Scanner;

scanner_Scanner scanner_create (char *path);
void scanner_destroy (scanner_Scanner scanner);

struct token_token scanner_getToken (scanner_Scanner scanner);
struct token_token scanner_peekToken (scanner_Scanner scanner);
void scanner_expectToken (scanner_Scanner scanner, enum token_type type);
bool scanner_consumeToken (scanner_Scanner scanner, enum token_type type);

#endif
