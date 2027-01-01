#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "hash.h"
#include "signatures_db.h"

int is_file_correct(const char *path) {
	struct stat info;
	stat(path, &info);

	if(!S_ISREG(info.st_mode)) {
		return 1;
	}

	return 0;
}

int is_file_size_flagged(const char *path) {
    struct stat info;
    stat(path, &info);

    long long size = info.st_size;

    return is_size_in_db(size);
}

int is_checksum_flagged(FILE *file, const char *path, uint8_t *directory_check) {
    if (*directory_check == 0) {
        if(is_file_correct(path) != 0) {
            fprintf(stderr, "Error: Not a valid file\n");
            exit(EXIT_FAILURE);
        } else if(file == NULL) {
            fprintf(stderr, "Error: Cannot open file\n");
            exit(EXIT_FAILURE);
        }
    } else {
        if(is_file_correct(path) != 0 || file == NULL) return 0;
    }

    if (is_file_size_flagged(path) == 1) return 1; 

    unsigned char file_signature[32];
    calculate_sha256_sum(file, file_signature);

    printf("%s: ", path);
        
    // DEBUG: Temporarily printing signature
    for (size_t i = 0; i < sizeof(file_signature); i++) {
        printf("%02x", file_signature[i]);
    }
    printf("\n");
    
    return 0;
}
