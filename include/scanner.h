#ifndef scanner_h
#define scanner_h

#include "token.h"

void set_scanner_source(char *source);
struct token get_token(void);

#endif
