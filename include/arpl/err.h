#ifndef arpl_ERR_H
#define arpl_ERR_H

#include <stdarg.h>

#include "token.h"

void err (struct token_token location, char *format, ...);
void verr (struct token_token location, char *format, va_list args);

#endif
