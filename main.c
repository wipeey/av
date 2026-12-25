#include <stdio.h>
#include <openssl/evp.h>
#include <sys/stat.h>

void CalculateSHA256sum(FILE *file, unsigned char out[32]) {
	EVP_MD_CTX *mdctx = EVP_MD_CTX_new();
	unsigned int md_len;
	unsigned char fileReadBuffer[4096];
	size_t ret;

	EVP_DigestInit_ex2(mdctx, EVP_sha256(), NULL);

	ret = fread(fileReadBuffer, 1, sizeof(fileReadBuffer), file);
	while (ret > 0) {
		EVP_DigestUpdate(mdctx, fileReadBuffer, ret);
		ret = fread(fileReadBuffer, 1, sizeof(fileReadBuffer), file);
	}
	EVP_DigestFinal_ex(mdctx, out, &md_len);
	
	EVP_MD_CTX_free(mdctx);
}

int IsFileCorrect(FILE *file, const char *path, char *programName) {
	if (file == NULL) {
		printf("Usage: %s <file>\n", programName);
		return 1;
	} 

	struct stat info;
	stat(path, &info);
	if(!S_ISREG(info.st_mode)) {
		printf("Error: %s is not a valid file!\n", path);
		return 1;
	}

	return 0;
}

int main(int argc, char *argv[]){
	const char *filePath = argc > 1 ? argv[1] : NULL;
    FILE *inputFile = fopen(filePath, "rb");

	if(IsFileCorrect(inputFile, filePath, argv[0]) != 0) return 1;

	unsigned char fileSignature[32];
	CalculateSHA256sum(inputFile,fileSignature);

	// DEBUG: Temporarily printing signature
	for(unsigned int i = 0; i < sizeof(fileSignature); i++) {
		printf("%02x", fileSignature[i]);
	}
	printf("\n");

	fclose(inputFile);

	return 0;
}
