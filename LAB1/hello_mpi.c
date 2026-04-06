// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    printf(" [Ghayoor 2023-CS-126] Hello from process %d of %d\n", world_rank, world_size);

    MPI_Finalize();
    return 0;
}