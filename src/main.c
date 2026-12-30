#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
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

	const char *path = argv[optind];

    // DEBUG: Temporarily hardcode bad signature for test purposes
    unsigned char bad_signature[32];
    if (hex_to_bytes("ed63edc2bd728cbd34bcc07df4f62c85eaff220b513f480bc4bd884bb6d7dc14", bad_signature) != 0) return 1;

    if(!directory_check) {
        FILE *input_file = fopen(path, "rb");

        if(is_file_correct(path) != 0) {
            fprintf(stderr, "Invalid file\n");
            exit(EXIT_FAILURE);
        }

        unsigned char file_signature[32];
        calculate_sha256_sum(input_file, file_signature);
        
        // DEBUG: Temporarily printing signature
        for(size_t i = 0; i < sizeof(file_signature); i++) {
            printf("%02x", file_signature[i]);
        }
        printf("\n");
        
        if (memcmp(file_signature, bad_signature, 32) == 0) printf("Bad signature!\n");

        fclose(input_file);
    } else {
        DIR *dir = opendir(path);
        struct dirent *de; 

        if (dir == NULL) {
            fprintf(stderr, "Could not open current directory\n");
            exit(EXIT_FAILURE);
        }

        while ((de = readdir(dir)) != NULL) {
            int fp_len = snprintf(NULL, 0, "%s/%s", path, de->d_name);
            char *full_path = malloc(fp_len+1);
            snprintf(full_path, fp_len+1, "%s/%s", path, de->d_name);

            FILE *current_file = fopen(full_path, "rb");
            if(is_file_correct(full_path) == 0) {
                printf("%s: ", full_path);
                
                unsigned char file_signature[32];
                calculate_sha256_sum(current_file, file_signature);

                // DEBUG: Temporarily printing signature
                for(size_t i = 0; i < sizeof(file_signature); i++) {
                    printf("%02x", file_signature[i]);
                }
                
                printf("\n");
            }
            
            free(full_path);
            full_path=NULL;
        }

        closedir(dir);
    }

   exit(EXIT_SUCCESS);
}
