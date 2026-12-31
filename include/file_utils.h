#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "hash.h"

int is_file_correct(const char *path);
int is_checksum_flagged(FILE *file, const char *path, uint8_t *directory_check);

#endif
