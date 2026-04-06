// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <math.h>

#define N 1000000000 // 1 billion intervals

double f(double x) {
    return 4.0 / (1.0 + x * x);
}

int main(int argc, char** argv) {
    int my_id, num_procs;
    double local_sum = 0.0, global_sum = 0.0;
    double begin_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int n = N;
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    double h = 1.0 / n;
    
    int intervals_per_proc = n / num_procs;
    int remainder = n % num_procs;
    int start_index, end_index;

    if (my_id < remainder) {
        start_index = my_id * (intervals_per_proc + 1);
        end_index = start_index + intervals_per_proc + 1;
    } else {
        start_index = my_id * intervals_per_proc + remainder;
        end_index = start_index + intervals_per_proc;
    }

    // Synchronize processes to get accurate timings
    MPI_Barrier(MPI_COMM_WORLD);
    begin_time = MPI_Wtime();

    for (int i = start_index; i < end_index; i++) {
        double x = (i + 0.5) * h;
        local_sum += f(x);
    }
    local_sum *= h;

    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Pi = %.16f\n", global_sum);
        printf(" [Ghayoor 2023-CS-126] Time with %d processes = %f seconds\n", num_procs, end_time - begin_time);
    }

    MPI_Finalize();
    return 0;
}