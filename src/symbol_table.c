#include <stdlib.h>
#include <string.h>

#include "symbol_table.h"

struct scope {
	struct symbol *arr;
	size_t arr_len;
	size_t arr_cap;
};

static struct scope *sarr;
static size_t sarr_len;
static size_t sarr_cap;

void st_init(void)
{
	sarr_len = 0;
	sarr_cap = 1;
	sarr = malloc(sizeof(*sarr) * sarr_cap);
}

void st_open_scope(void)
{
	if (sarr_len == sarr_cap) {
		sarr_cap *= 2;
		sarr = realloc(sarr, sizeof(*sarr) * sarr_cap);
	}

	struct scope *scope = &sarr[sarr_len++];
	scope->arr_len = 0;
	scope->arr_cap = 1;
	scope->arr = malloc(sizeof(*scope->arr) * scope->arr_cap);
}

void st_close_scope(void)
{
	free(sarr[--sarr_len].arr);
}

void st_add(struct token id_token, struct dtype *dtype)
{
	static size_t uid = 0;

	struct scope *s = &sarr[sarr_len - 1];

	if (s->arr_len == s->arr_cap) {
		s->arr_cap *= 2;
		s->arr = realloc(s->arr, sizeof(*s->arr) * s->arr_cap);
	}

	s->arr[s->arr_len++] = (struct symbol){
		.id_token = id_token,
		.dtype = dtype,
		.uid = uid++,
	};
}

struct symbol st_get(struct token id_token)
{
	int depth = st_get_depth(id_token);
	struct scope scope = sarr[sarr_len - depth - 1];

	struct token a = id_token;
	struct token b;
	for (size_t i = 0; i < scope.arr_len; i++) {
		b = scope.arr[i].id_token;

		if (a.len == b.len && strncmp(a.lexeme, b.lexeme, a.len) == 0) {
			return scope.arr[i];
		}
	}

	abort();
}

static bool scope_contains(struct scope scope, struct token id_token)
{
	struct token a = id_token;
	struct token b;

	for (size_t i = 0; i < scope.arr_len; i++) {
		b = scope.arr[i].id_token;

		if (a.len == b.len && strncmp(a.lexeme, b.lexeme, a.len) == 0) {
			return true;
		}
	}

	return false;
}

int st_get_depth(struct token id_token)
{
	for (int i = sarr_len - 1; i >= 0; i--) {
		if (scope_contains(sarr[i], id_token)) {
			return sarr_len - i - 1;
		}
	}

	return -1;
}
