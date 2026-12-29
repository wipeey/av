#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/types.h>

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

int hex_to_bytes(const char *hex, unsigned char out[32]) {
    if (strlen(hex) != 64) return 1;
    for (size_t i = 0; i < 32; i++) {
        if (sscanf(hex + 2 * i, "%2hhx", &out[i]) != 1) return 1;
    }

    return 0;
}


