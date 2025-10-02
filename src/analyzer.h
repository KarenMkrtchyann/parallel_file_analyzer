#ifndef ANALYZER_H
#define ANALYZER_H

#include <pthread.h>

typedef struct {
    char *filename;
    char *keyword;
} file_task_t;

typedef struct {
    int total_lines;
    int total_words;
    int total_keyword;
    pthread_mutex_t lock;
} global_stats_t;

typedef struct {
    file_task_t *tasks;
    int start;
    int end;
    global_stats_t *global_stats;
} thread_arg_t;

// Function declarations
void analyze_file(const char *filename, const char *keyword, int *lines, int *words, int *keyword_count);
void *thread_worker(void *arg);
void add_to_global(global_stats_t *stats, int lines, int words, int keyword_count);

#endif
