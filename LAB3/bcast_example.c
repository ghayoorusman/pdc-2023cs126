// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int payload;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (my_id == 0) payload = 999;
    
    // Broadcast data instantly rather than utilizing manual sequential Point-to-Point routes
    MPI_Bcast(&payload, 1, MPI_INT, 0, MPI_COMM_WORLD);

    printf(" [Ghayoor 2023-CS-126] Process %d finalized payload: %d\n", my_id, payload);

    MPI_Finalize();
    return 0;
}
