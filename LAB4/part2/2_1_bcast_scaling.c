// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void manual_bcast(int *data, int tally, int root, MPI_Comm comm) {
    int my_id, num_procs;
    MPI_Comm_rank(comm, &my_id);
    MPI_Comm_size(comm, &num_procs);
    
    if (my_id == root) {
        for (int i = 0; i < num_procs; i++) {
            if (i != root) MPI_Send(data, tally, MPI_INT, i, 0, comm);
        }
    } else {
        MPI_Recv(data, tally, MPI_INT, root, 0, comm, MPI_STATUS_IGNORE);
    }
}

int main(int argc, char** argv) {
    int my_id;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    
    int size_val = 1000;
    int *data = (int*)malloc(size_val * sizeof(int));

    MPI_Barrier(MPI_COMM_WORLD);
    double t1 = MPI_Wtime();
    manual_bcast(data, size_val, 0, MPI_COMM_WORLD);
    MPI_Barrier(MPI_COMM_WORLD);
    double t2 = MPI_Wtime();

    MPI_Barrier(MPI_COMM_WORLD);
    double t3 = MPI_Wtime();
    MPI_Bcast(data, size_val, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Barrier(MPI_COMM_WORLD);
    double t4 = MPI_Wtime();

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Manual Bcast: %f s | MPI Bcast: %f s\n", t2 - t1, t4 - t3);
    }

    free(data);
    MPI_Finalize();
    return 0;
}
