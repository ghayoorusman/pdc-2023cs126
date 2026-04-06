// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int a = 1, b = 2, c = 3;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (num_procs != 2) {
        if (my_id == 0) printf(" [Ghayoor 2023-CS-126] Run with 2 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (my_id == 0) {
        MPI_Send(&a, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        MPI_Recv(&b, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, &status);
        printf(" [Ghayoor 2023-CS-126] P0: b = %d\n", b); 
    } else {
        MPI_Recv(&c, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        MPI_Send(&c, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
        printf(" [Ghayoor 2023-CS-126] P1: c = %d\n", c);
    }

    MPI_Finalize();
    return 0;
}
