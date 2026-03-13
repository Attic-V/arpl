#ifndef arpl_ERR_H
#define arpl_ERR_H

#include <stdarg.h>

#include "token.h"

void err (Token location, char *format, ...);
void verr (Token location, char *format, va_list args);

#endif
