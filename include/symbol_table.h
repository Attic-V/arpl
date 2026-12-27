#ifndef symbol_table_h
#define symbol_table_h

#include <stdbool.h>

#include "dtype.h"
#include "token.h"

void st_init(void);

void st_add(struct token id_token, struct dtype *dtype);
bool st_contains(struct token id_token);

#endif
