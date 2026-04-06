// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int a = 0, b = 0;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (my_id == 0) a = 5;

    MPI_Bcast(&a, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        MPI_Send(&a, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        MPI_Recv(&b, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    } else if (my_id == 1) {
        MPI_Recv(&b, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        b += a;
        MPI_Send(&b, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
    }

    printf(" [Ghayoor 2023-CS-126] Rank %d: b = %d\n", my_id, b);
    
    MPI_Finalize();
    return 0;
}
