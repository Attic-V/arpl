/** @file */

#ifndef scanner_h
#define scanner_h

#include "token.h"

/**
 * Read an input string and return a token buffer.
 */
Token *scan(char *source);

#endif
