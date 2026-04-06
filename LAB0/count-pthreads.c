// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 100000000
#define TARGET 42
#define NUM_THREADS 4

int *data_buffer;
long global_count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Structure to pass begin_time and end_time indices to a thread
typedef struct {
    long begin_time;
    long end_time;
} ThreadArgs;

void* count_chunk(void* arg) {
    ThreadArgs *args = (ThreadArgs*) arg;
    long local_count = 0;

    // Count in this thread's chunk
    for (long i = args->begin_time; i < args->end_time; i++) {
        if (data_buffer[i] == TARGET) {
            local_count++;
        }
    }

    // Add local tally to global tally (critical section)
    pthread_mutex_lock(&mutex);
    global_count += local_count;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    data_buffer = malloc(N * sizeof(int));
    if (!data_buffer) { 
        perror("malloc"); 
        return 1; 
    }

    // Fill array with random numbers
    srand(time(NULL));
    for (long i = 0; i < N; i++) {
        data_buffer[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    ThreadArgs args[NUM_THREADS];
    long chunk_size = N / NUM_THREADS;

    clock_t begin_time = clock();

    // Create threads
    for (int t = 0; t < NUM_THREADS; t++) {
        args[t].begin_time = t * chunk_size;
        // Last thread takes the remainder to handle cases where N not divisible
        args[t].end_time = (t == NUM_THREADS - 1) ? N : (t + 1) * chunk_size;
        pthread_create(&threads[t], NULL, count_chunk, &args[t]);
    }

    // Wait for all threads to finish
    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    clock_t end_time = clock();
    double elapsed = (double)(end_time - begin_time) / CLOCKS_PER_SEC;

    printf(" [Ghayoor 2023-CS-126] Count = %ld\n", global_count);
    printf(" [Ghayoor 2023-CS-126] Time with %d threads = %.2f seconds\n", NUM_THREADS, elapsed);

    free(data_buffer);
    pthread_mutex_destroy(&mutex);
    return 0;
}