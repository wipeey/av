#include <stdio.h>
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

