#ifndef SCANNER_API_H
#define SCANNER_API_H

#include "file.h"

#include "token.h"

struct scanner_scanner;

struct scanner_scanner *scanner_create (void);
void scanner_destroy (struct scanner_scanner *scanner);
void scanner_attach (struct scanner_scanner *scanner, struct file_reader *reader);
void scanner_detach (struct scanner_scanner *scanner);
struct token_token *scanner_getToken (struct scanner_scanner *scanner);

#endif

