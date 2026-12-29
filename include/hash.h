#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/types.h>

void calculate_sha256_sum(FILE *file, unsigned char out[32]);
int hex_to_bytes(const char *hex, unsigned char out[32]);

#endif
