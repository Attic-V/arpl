#ifndef symbol_table_h
#define symbol_table_h

#include <stdbool.h>

#include "token.h"

void st_init(void);

void st_add(struct token id_token);
bool st_contains(struct token id_token);

#endif
