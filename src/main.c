#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "hash.h"
#include "file_utils.h"

void print_usage(const char *command) {
    fprintf(stderr,
            "Usage: %s <file>\n"
            "       %s -r <directory>\n",
            command, command);
}

int main(int argc, char *argv[]){
    uint8_t directory_check = 0;
    int opt;

    while ((opt = getopt(argc, argv, "r")) != -1) {
        switch (opt) {
        case 'r':
            directory_check = 1;
            break;
        default:
            print_usage(argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    if (argc - optind < 1) {
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

	const char *file_path = argv[optind];

    if(!directory_check) {
        FILE *input_file = fopen(file_path, "rb");

        if(is_file_correct(file_path) != 0) return 1;

        unsigned char file_signature[32];
        calculate_sha256_sum(input_file, file_signature);
        
        // DEBUG: Temporarily hardcode bad signature for test purposes
        unsigned char bad_signature[32];
        if (hex_to_bytes("ed63edc2bd728cbd34bcc07df4f62c85eaff220b513f480bc4bd884bb6d7dc14", bad_signature) != 0) return 1;

        // DEBUG: Temporarily printing signature
        for(size_t i = 0; i < sizeof(file_signature); i++) {
            printf("%02x", file_signature[i]);
        }
        printf("\n");
        
        if (memcmp(file_signature, bad_signature, 32) == 0) printf("Bad signature!\n");

        fclose(input_file);
    } else {
        printf("Recursive directory checking not supported yet :(\n");
        exit(EXIT_FAILURE);
    }

   exit(EXIT_SUCCESS);
}
