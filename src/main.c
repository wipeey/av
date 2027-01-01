#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include "file_utils.h"

void print_usage(const char *command) {
    fprintf(stderr,
            "Usage: %s <file>\n"
            "       %s -h (show help page)\n"
            "       %s -r <directory>\n",
            command, command, command);
}

int main(int argc, char *argv[]){
    uint8_t directory_check = 0;
    int opt;

    while ((opt = getopt(argc, argv, "rh")) != -1) {
        switch (opt) {
        case 'r':
            directory_check = 1;
            break;
        case 'h':
            print_usage(argv[0]);
            exit(EXIT_SUCCESS);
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

    if(!directory_check) {
        FILE *input_file = fopen(path, "rb");

        if (is_checksum_flagged(input_file, path, &directory_check) == 1) printf("%s: file safe\n", path); 

        fclose(input_file);
    } else {
        DIR *dir = opendir(path);
        struct dirent *de; 

        if (dir == NULL) {
            fprintf(stderr, "Error: Could not open directory\n");
            exit(EXIT_FAILURE);
        }

        while ((de = readdir(dir)) != NULL) {
            int fp_len = snprintf(NULL, 0, "%s/%s", path, de->d_name);
            char *full_path = malloc(fp_len+1);
            snprintf(full_path, fp_len+1, "%s/%s", path, de->d_name);

            FILE *current_file = fopen(full_path, "rb");
            
            if (is_checksum_flagged(current_file, full_path, &directory_check)) printf("%s: file safe\n", de->d_name);
            
            free(full_path);
            full_path=NULL;
        }

        closedir(dir);
    }

   exit(EXIT_SUCCESS);
}
