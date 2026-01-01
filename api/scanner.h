#ifndef SCANNER_API_H
#define SCANNER_API_H

#include <stdio.h>

#include "token.h"

typedef struct scanner_scanner *scanner_Scanner;

scanner_Scanner scanner_create (FILE *stream);

void scanner_destroy (scanner_Scanner scanner);

struct token_token *scanner_getToken (scanner_Scanner scanner);
token_Token scanner_peekToken (scanner_Scanner scanner);
void scanner_consumeToken (scanner_Scanner scanner);

#endif

