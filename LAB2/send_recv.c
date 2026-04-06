// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int data;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (num_procs < 2) {
        if (my_id == 0) printf(" [Ghayoor 2023-CS-126] Requires at least 2 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (my_id == 0) {
        data = 42;
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf(" [Ghayoor 2023-CS-126] Process 0 sent data: %d\n", data);
    } else if (my_id == 1) {
        MPI_Recv(&data, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf(" [Ghayoor 2023-CS-126] Process 1 received data: %d\n", data);
    }

    MPI_Finalize();
    return 0;
}
