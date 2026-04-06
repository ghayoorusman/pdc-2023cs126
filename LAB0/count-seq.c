// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000 // 100 million elements
#define TARGET 42

int main() {
    int *data_buffer = malloc(N * sizeof(int));
    if (!data_buffer) { 
        perror("malloc"); 
        return 1; 
    }

    // Fill array with random numbers 0-99
    srand(time(NULL));
    for (long i = 0; i < N; i++) {
        data_buffer[i] = rand() % 100;
    }

    clock_t begin_time = clock();
    
    long tally = 0;
    for (long i = 0; i < N; i++) {
        if (data_buffer[i] == TARGET) {
            tally++;
        }
    }
    
    clock_t end_time = clock();
    double elapsed = (double)(end_time - begin_time) / CLOCKS_PER_SEC;

    printf(" [Ghayoor 2023-CS-126] Count = %ld\n", tally);
    printf(" [Ghayoor 2023-CS-126] Time = %.2f seconds\n", elapsed);

    free(data_buffer);
    return 0;
}