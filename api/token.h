#ifndef TOKEN_API_H
#define TOKEN_API_H

typedef struct token_token *token_Token;

token_Token token_createEof (void);

token_Token token_createNewline (void);

token_Token token_createNumber (int value);

token_Token token_copy (token_Token token);

void token_destroy (token_Token token);

char *token_format (token_Token token);

bool token_isEof (token_Token token);

bool token_isNewline (token_Token token);

bool token_isNumber (token_Token token);

int token_getNumberValue (token_Token token);

#endif
