#include <stdio.h>
#include <stdlib.h>

int is_size_in_db(long long size) {
    FILE *db = fopen("data/signatures.dat", "r");
    if (db == NULL) { fprintf(stderr, "Critical: Cannot open data/signatures.dat database"); exit(EXIT_FAILURE); }

    char line[256];
    long long db_size;
    
    while (fgets(line, sizeof(line), db) != NULL) {
        if (sscanf(line, "%lld,", &db_size) != 1) continue;
        if (db_size == size) return 0;
    }

    return 1;
}
