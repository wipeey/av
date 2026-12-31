#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "hash.h"

int is_file_correct(const char *path) {
	struct stat info;
	stat(path, &info);

	if(!S_ISREG(info.st_mode)) {
		return 1;
	}

	return 0;
}

int is_checksum_flagged(FILE *file, const char *path, uint8_t *directory_check) {
    // DEBUG: Temporarily hardcode bad signature for test purposes
    unsigned char bad_signature[32];
    if (hex_to_bytes("ed63edc2bd728cbd34bcc07df4f62c85eaff220b513f480bc4bd884bb6d7dc14", bad_signature) != 0) return 1;
    
    if(*directory_check == 0) {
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

    unsigned char file_signature[32];
    calculate_sha256_sum(file, file_signature);

    printf("%s: ", path);
        
    // DEBUG: Temporarily printing signature
    for(size_t i = 0; i < sizeof(file_signature); i++) {
        printf("%02x", file_signature[i]);
    }
    printf("\n");
    
    if (memcmp(file_signature, bad_signature, 32) == 0) printf("Bad signature!\n");

    return 0;
}
