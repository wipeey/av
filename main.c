#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <openssl/evp.h>
#include <sys/stat.h>

void calculate_sha256_sum(FILE *file, unsigned char out[32]) {
	EVP_MD_CTX *mdctx = EVP_MD_CTX_new();
	unsigned int md_len;
	unsigned char file_read_buffer[4096];
	size_t ret;

	EVP_DigestInit_ex2(mdctx, EVP_sha256(), NULL);

	ret = fread(file_read_buffer, 1, sizeof(file_read_buffer), file);

	while (ret > 0) {
		EVP_DigestUpdate(mdctx, file_read_buffer, ret);
		ret = fread(file_read_buffer, 1, sizeof(file_read_buffer), file);
	}

	EVP_DigestFinal_ex(mdctx, out, &md_len);
	
	EVP_MD_CTX_free(mdctx);
}

int is_file_correct(const char *path) {
	struct stat info;
	stat(path, &info);

	if(!S_ISREG(info.st_mode)) {
		fprintf(stderr, "%s is not a valid file\n", path);
		return 1;
	}

	return 0;
}

int hex_to_bytes(const char *hex, unsigned char out[32]) {
    if (strlen(hex) != 64) return 1;
    for (size_t i = 0; i < 32; i++) {
        if (sscanf(hex + 2 * i, "%2hhx", &out[i]) != 1) return 1;
    }

    return 0;
}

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
