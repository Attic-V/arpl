#ifndef SCANNER_API_H
#define SCANNER_API_H

#include "file.h"
#include "token.h"

/**
 * \defgroup scanner_api Scanner API
 * \brief Perform lexical analysis.
 */

/**
 * \brief Scanner object type.
 * \ingroup scanner_api
 */
typedef struct scanner_scanner *scanner_Scanner;

/**
 * \brief Create a scanner object.
 * \ingroup scanner_api
 *
 * \return Scanner.
 */
scanner_Scanner scanner_create (void);

/**
 * \brief Destroy a scanner object.
 * \ingroup scanner_api
 *
 * \param scanner Scaner.
 */
void scanner_destroy (scanner_Scanner scanner);

/**
 * \brief Attach a scanner to a file reader.
 * \ingroup scanner_api
 *
 * \param scanner
 * \param reader
 */
void scanner_attach (scanner_Scanner scanner, struct file_reader *reader);

/**
 * \brief Detach a scanner from a file reader.
 * \ingroup scanner_api
 *
 * \param scanner
 */
void scanner_detach (scanner_Scanner scanner);

/**
 * \brief Get the next unconsumed token from a scanner.
 * \ingroup scanner_api
 *
 * \param scanner
 * \return token
 *
 * \important The token must be destroyed with `token_destroy()`.
 */
struct token_token *scanner_getToken (scanner_Scanner scanner);

#endif

