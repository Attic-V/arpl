#ifndef symbol_table_h
#define symbol_table_h

#include <stdbool.h>

#include "dtype.h"
#include "token.h"

struct symbol {
	struct token id_token;
	struct dtype *dtype;
	size_t uid;
};

void st_init(void);

void st_open_scope(void);
void st_close_scope(void);

void st_add(struct token id_token, struct dtype *dtype);
struct symbol st_get(struct token id_token);

int st_get_depth(struct token id_token);

#endif
