#ifndef FILE_INTERNAL_H
#define FILE_INTERNAL_H

#include "api.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct file_reader {
	FILE *file;
};

#endif

