#ifndef FILE_API_H
#define FILE_API_H

/**
 * @defgroup file_api File API
 * @brief Utilities for working with files.
 */

/**
 * @brief Reader type.
 * @ingroup file_api
 */
typedef struct file_reader *file_Reader;

/**
 * @brief Open a file at a path.
 * @ingroup file_api
 *
 * @param path File path.
 * @return A reader.
 */
file_Reader file_open (char *path);

/**
 * @brief Get the next character from a file reader.
 * @ingroup file_api
 *
 * @param reader
 * @return The character given by the reader.
 */
int file_getChar (file_Reader reader);

/**
 * @brief Close a reader.
 * @ingroup file_api
 *
 * @param reader
 */
void file_close (file_Reader reader);

/**
 * @brief Get the next character from a file reader without consuming it.
 * @ingroup file_api
 *
 * @param reader
 * @return The character given by the reader.
 */
int file_peekChar (file_Reader reader);

#endif

