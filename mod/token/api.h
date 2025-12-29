#ifndef TOKEN_API_H
#define TOKEN_API_H

/**
 * \defgroup token_api Token API
 */

/**
 * \brief Token
 * \ingroup token_api
 */
typedef struct token_token *token_Token;

/**
 * \brief Create an EOF token.
 * \ingroup token_api
 *
 * \return Token.
 */
token_Token token_createEof (void);

/**
 * \brief Create a newline token.
 * \ingroup token_api
 *
 * \return Token.
 */
token_Token token_createNewline (void);

/**
 * \brief Create a number token.
 * \ingroup token_api
 *
 * \param value Number value.
 * \return Token.
 */
token_Token token_createNumber (int value);

/**
 * \brief Create an unexpected character token.
 * \ingroup token_api
 *
 * \param c The unexpected character.
 * \return Token.
 */
token_Token token_createUnexpected (char c);

/**
 * \brief Deep copy a token.
 * \ingroup token_api
 *
 * \param token The token to copy.
 * \return A copy of the token.
 */
token_Token token_copy (token_Token token);

/**
 * \brief Destroy a token.
 * \ingroup token_api
 *
 * \param token The token to destroy.
 */
void token_destroy (token_Token token);

/**
 * \brief Get the string representation of a token.
 * \ingroup token_api
 *
 * \param token The token to format.
 * \return String representation of the token.
 *
 * \note The string must be freed with `free()`.
 */
char *token_format (token_Token token);

/**
 * \brief Check if a token is EOF.
 * \ingroup token_api
 *
 * \param token
 * \return bool
 */
bool token_isEof (token_Token token);

/**
 * \brief Check if a token is a newline.
 * \ingroup token_api
 *
 * \param token
 * \return bool
 */
bool token_isNewline (token_Token token);

/**
 * \brief Check if a token is a number.
 * \ingroup token_api
 *
 * \param token
 * \return bool
 */
bool token_isNumber (token_Token token);

/**
 * \brief Check if a token is unexpected.
 * \ingroup token_api
 *
 * \param token
 * \return bool
 */
bool token_isUnexpected (token_Token token);

/**
 * \brief Get the value of a number token.
 * \ingroup token_api
 *
 * \param token
 * \return value
 *
 * \warning Using this on a non number token will result in undefined behavior.
 *
 * \see `token_isNumber()`
 */
int token_getNumberValue (token_Token token);

/**
 * \brief Get the character of an unexpected token.
 * \ingroup token_api
 *
 * \param token
 * \return character
 *
 * \warning Using this on a non unexpected token will result in undefined
 * behavior.
 *
 * \see `token_isUnexpected()`
 */
char token_getUnexpectedC (token_Token token);

#endif
