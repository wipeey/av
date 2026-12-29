#include <stdio.h>
#include <sys/stat.h>

int is_file_correct(const char *path) {
	struct stat info;
	stat(path, &info);

	if(!S_ISREG(info.st_mode)) {
		fprintf(stderr, "%s is not a valid file\n", path);
		return 1;
	}

	return 0;
}
