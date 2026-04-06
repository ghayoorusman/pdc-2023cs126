// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 100000000
#define TARGET 42
#define NUM_THREADS 4

int *data_buffer;
int found_index = -1;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* search_chunk(void* arg) {
    long begin_time = *(long*)arg;
    long end_time = begin_time + N / NUM_THREADS;
    
    if (begin_time == (NUM_THREADS - 1) * N / NUM_THREADS) {
        end_time = N; // last chunk
    }

    for (long i = begin_time; i < end_time; i++) {
        // Check if target already found by another thread
        pthread_mutex_lock(&lock);
        int stop = (found_index != -1);
        pthread_mutex_unlock(&lock);

        if (stop) {
            break;
        }

        if (data_buffer[i] == TARGET) {
            pthread_mutex_lock(&lock);
            if (found_index == -1) {
                found_index = i; // first thread to find sets index
            }
            pthread_mutex_unlock(&lock);
            break;
        }
    }
    return NULL;
}

int main() {
    data_buffer = malloc(N * sizeof(int));
    if (!data_buffer) {
        perror("malloc");
        return 1;
    }

    // Fill with random numbers 0-99
    srand(time(NULL));
    for (long i = 0; i < N; i++) {
        data_buffer[i] = rand() % 100;
    }

    // Place target at a random position (or not at all)
    data_buffer[N/2] = TARGET; // example

    pthread_t threads[NUM_THREADS];
    long starts[NUM_THREADS];
    
    clock_t start_time = clock();

    for (int t = 0; t < NUM_THREADS; t++) {
        starts[t] = t * (N / NUM_THREADS);
        pthread_create(&threads[t], NULL, search_chunk, &starts[t]);
    }

    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }
    
    clock_t end_time = clock();
    double elapsed = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    if (found_index != -1) {
        printf(" [Ghayoor 2023-CS-126] Found at index %d\n", found_index);
    } else {
        printf(" [Ghayoor 2023-CS-126] Not found\n");
    }
    
    printf(" [Ghayoor 2023-CS-126] Time = %.2f seconds\n", elapsed);

    free(data_buffer);
    return 0;
}