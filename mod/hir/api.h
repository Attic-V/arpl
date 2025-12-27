#ifndef HIR_API_H
#define HIR_API_H

struct hir_hir;

struct hir_hir *hir_createNumber (int value);

struct hir_hir *hir_copy (struct hir_hir *hir);

void hir_destroy (struct hir_hir *hir);
void hir_display (struct hir_hir *hir);
char *hir_format (struct hir_hir *hir);

bool hir_isNumber (struct hir_hir *hir);

int hir_getNumberValue (struct hir_hir *hir);

#endif
