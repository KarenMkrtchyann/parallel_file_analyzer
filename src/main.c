#include "analyzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <keyword> <file1> [file2 ...]\n", argv[0]);
        return 1;
    }

    int num_files = argc - 2;
    file_task_t tasks[num_files];
    for (int i = 0; i < num_files; i++) {
        tasks[i].filename = argv[i + 2];
        tasks[i].keyword = argv[1];
    }

    global_stats_t global_stats = {0, 0, 0, PTHREAD_MUTEX_INITIALIZER};

    int threads_to_use = num_files < MAX_THREADS ? num_files : MAX_THREADS;
    pthread_t threads[threads_to_use];
    thread_arg_t args[threads_to_use];

    int chunk = (num_files + threads_to_use - 1) / threads_to_use;
    for (int i = 0; i < threads_to_use; i++) {
        args[i].tasks = tasks;
        args[i].start = i * chunk;
        args[i].end = (i + 1) * chunk < num_files ? (i + 1) * chunk : num_files;
        args[i].global_stats = &global_stats;
        pthread_create(&threads[i], NULL, thread_worker, &args[i]);
    }

    for (int i = 0; i < threads_to_use; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nTotal: Lines: %d | Words: %d | '%s': %d\n",
           global_stats.total_lines,
           global_stats.total_words,
           argv[1],
           global_stats.total_keyword);

    return 0;
}
