#include "../src/analyzer.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a small test file
    const char *test_file = "test1.txt";
    FILE *fp = fopen(test_file, "w");
    fprintf(fp, "hello world\nhello C\nhello keyword\n");
    fclose(fp);

    int lines, words, keyword_count;
    analyze_file(test_file, "hello", &lines, &words, &keyword_count);

    if (lines != 3 || words != 6 || keyword_count != 3) {
        printf("Test failed!\n");
        return 1;
    }

    printf("Test passed!\n");
    return 0;
}
