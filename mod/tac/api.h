#ifndef TAC_API_H
#define TAC_API_H

struct tac_tac;

struct tac_tac *tac_createNumber (int value);

struct tac_tac *tac_copy (struct tac_tac *tac);

void tac_destroy (struct tac_tac *tac);
void tac_display (struct tac_tac *tac);
char *tac_format (struct tac_tac *tac);

bool tac_isNumber (struct tac_tac *tac);

int tac_getNumberValue (struct tac_tac *tac);

#endif
