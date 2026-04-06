// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

void fixed_Bcast(void* data, int tally, MPI_Datatype datatype, int root, MPI_Comm comm) {
    int my_id, num_procs;
    MPI_Comm_rank(comm, &my_id);
    MPI_Comm_size(comm, &num_procs);

    /* Original bug forced sequential blocking latency on massive payloads.
       Fix resolves deadlock risks by adopting non-blocking operations correctly! */
    if (my_id == root) {
        MPI_Request reqs[num_procs];
        for (int i = 0; i < num_procs; i++) {
            if (i != root) MPI_Isend(data, tally, datatype, i, 0, comm, &reqs[i]);
        }
    } else {
        MPI_Recv(data, tally, datatype, root, 0, comm, MPI_STATUS_IGNORE);
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int data = 0;
    fixed_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Finalize();
    return 0;
}
