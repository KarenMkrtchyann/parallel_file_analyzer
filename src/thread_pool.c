#include "analyzer.h"
#include <stdio.h>
#include <stdlib.h>

void add_to_global(global_stats_t *stats, int lines, int words, int keyword_count) {
    pthread_mutex_lock(&stats->lock);
    stats->total_lines += lines;
    stats->total_words += words;
    stats->total_keyword += keyword_count;
    pthread_mutex_unlock(&stats->lock);
}

void *thread_worker(void *arg) {
    thread_arg_t *targ = (thread_arg_t *)arg;
    for (int i = targ->start; i < targ->end; i++) {
        int lines, words, keyword_count;
        analyze_file(targ->tasks[i].filename, targ->tasks[i].keyword, &lines, &words, &keyword_count);
        printf("File: %s | Lines: %d | Words: %d | '%s': %d\n",
               targ->tasks[i].filename, lines, words, targ->tasks[i].keyword, keyword_count);
        add_to_global(targ->global_stats, lines, words, keyword_count);
    }
    return NULL;
}
