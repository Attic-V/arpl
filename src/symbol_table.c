#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"

static struct token *st_arr;
static size_t st_arr_len;
static size_t st_arr_cap;

void st_init(void)
{
	st_arr_len = 0;
	st_arr_cap = 1;
	st_arr = malloc(sizeof(*st_arr) * st_arr_cap);
}

void st_add(struct token id_token)
{
	if (st_arr_len == st_arr_cap) {
		st_arr_cap *= 2;
		st_arr = realloc(st_arr, sizeof(*st_arr) * st_arr_cap);
	}

	st_arr[st_arr_len++] = id_token;
}

bool st_contains(struct token id_token)
{
	struct token a = id_token;
	struct token b;

	for (size_t i = 0; i < st_arr_len; i++) {
		b = st_arr[i];

		if (a.len == b.len && strncmp(a.lexeme, b.lexeme, a.len) == 0) {
			return true;
		}
	}

	return false;
}
