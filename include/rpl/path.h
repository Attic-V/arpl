#ifndef rpl_PATH_H
#define rpl_PATH_H

#include <stdbool.h>

char *path_getAbsolute(char *path);
char *path_removeExtension(char *path);
bool path_hasSuffix(char *path, char *suffix);

#endif
