// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000 // sum_val number of elements
#define TARGET 42

int main(int argc, char** argv) {
    int my_id, num_procs;
    long local_count = 0;
    long global_count = 0;
    double begin_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    // Determine how many elements each process gets
    long elements_per_proc = N / num_procs;
    long remainder = N % num_procs;
    long local_n;

    if (my_id < remainder) {
        local_n = elements_per_proc + 1;
    } else {
        local_n = elements_per_proc;
    }

    // Allocate local array
    int *local_arr = (int*) malloc(local_n * sizeof(int));
    if (!local_arr) {
        fprintf(stderr, "Process %d: malloc failed\n", my_id);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Seed random number generator differently for each process
    srand(time(NULL) + my_id);

    // Fill local array with random numbers 0-99
    for (long i = 0; i < local_n; i++) {
        local_arr[i] = rand() % 100;
    }

    // Synchronize before timing
    MPI_Barrier(MPI_COMM_WORLD);
    begin_time = MPI_Wtime();

    // Count occurrences of TARGET in local chunk
    for (long i = 0; i < local_n; i++) {
        if (local_arr[i] == TARGET) {
            local_count++;
        }
    }

    // Reduce all local counts to global tally on my_id 0
    MPI_Reduce(&local_count, &global_count, 1, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Total tally = %ld\n", global_count);
        printf(" [Ghayoor 2023-CS-126] Time with %d processes = %f seconds\n", num_procs, end_time - begin_time);
    }

    free(local_arr);
    MPI_Finalize();
    return 0;
}