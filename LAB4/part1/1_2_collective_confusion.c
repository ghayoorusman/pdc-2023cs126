// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int data;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (my_id == 0) data = 99;
    
    MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 1) data = 100;
    
    MPI_Bcast(&data, 1, MPI_INT, 1, MPI_COMM_WORLD);

    printf(" [Ghayoor 2023-CS-126] Rank %d: data = %d\n", my_id, data);

    MPI_Finalize();
    return 0;
}
