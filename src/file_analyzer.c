#include "analyzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void analyze_file(const char *filename, const char *keyword, int *lines, int *words, int *keyword_count) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror(filename);
        *lines = *words = *keyword_count = 0;
        return;
    }

    char buffer[1024];
    *lines = *words = *keyword_count = 0;

    while (fgets(buffer, sizeof(buffer), fp)) {
        (*lines)++;

        char *token = strtok(buffer, " \t\n");
        while (token) {
            (*words)++;
            if (strcmp(token, keyword) == 0) (*keyword_count)++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(fp);
}
