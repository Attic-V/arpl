#ifndef scanner_h
#define scanner_h

#include "token.h"

void init_scanner(char *source);
struct token get_token(void);

#endif
