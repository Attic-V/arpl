#ifndef rpl_PATH_H
#define rpl_PATH_H

#include <stdbool.h>

bool path_hasSuffix(char *path, char *suffix);
char *path_canonicalDir(char *path);

#endif
