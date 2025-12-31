#ifndef TAC_API_H
#define TAC_API_H

/**
 * \defgroup tac_api TAC Api
 * \brief Three Address Code
 *
 * This API will change in the near future and is not documented as a result.
 */

typedef struct tac_tac *tac_Tac;

tac_Tac tac_createNumber (int value);

tac_Tac tac_copy (tac_Tac tac);

void tac_destroy (tac_Tac tac);
void tac_display (tac_Tac tac);
char *tac_format (tac_Tac tac);

bool tac_isNumber (tac_Tac tac);

int tac_getNumberValue (tac_Tac tac);

#endif
