// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int local_val = my_id + 1;
    int received_accum = 0;

    if (my_id > 0) {
        MPI_Recv(&received_accum, 1, MPI_INT, my_id - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
    
    int total_accum = received_accum + local_val;
    
    if (my_id < num_procs - 1) {
        MPI_Send(&total_accum, 1, MPI_INT, my_id + 1, 0, MPI_COMM_WORLD);
    }

    printf(" [Ghayoor 2023-CS-126] Rank %d pipeline sum_val: %d\n", my_id, total_accum);

    MPI_Finalize();
    return 0;
}
