#ifndef TOKEN_API_H
#define TOKEN_API_H

struct token_token;

struct token_token *token_createEof (void);
struct token_token *token_createNewline (void);
struct token_token *token_createNumber (int value);
struct token_token *token_createUnexpected (char c);

struct token_token *token_copy (struct token_token *token);

void token_destroy (struct token_token *token);
char *token_format (struct token_token *token);

bool token_isEof (struct token_token *token);
bool token_isNewline (struct token_token *token);
bool token_isNumber (struct token_token *token);
bool token_isUnexpected (struct token_token *token);

int token_getNumberValue (struct token_token *token);
char token_getUnexpectedC (struct token_token *token);

#endif
