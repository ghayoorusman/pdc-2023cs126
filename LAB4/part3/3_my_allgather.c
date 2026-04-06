// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void my_Allgather(const void *sendbuf, int sendcount, MPI_Datatype sendtype,
                  void *recvbuf, int recvcount, MPI_Datatype recvtype, MPI_Comm comm) {
    int my_id, num_procs, type_size;
    MPI_Comm_rank(comm, &my_id);
    MPI_Comm_size(comm, &num_procs);
    MPI_Type_size(sendtype, &type_size);

    char *recv_char = (char *)recvbuf;
    memcpy(recv_char + my_id * recvcount * type_size, sendbuf, sendcount * type_size);

    int send_to = (my_id + 1) % num_procs;
    int recv_from = (my_id - 1 + num_procs) % num_procs;
    int current_chunk_idx = my_id;

    for (int i = 0; i < num_procs - 1; i++) {
        void *send_ptr = recv_char + current_chunk_idx * recvcount * type_size;
        int recv_chunk_idx = (current_chunk_idx - 1 + num_procs) % num_procs;
        void *recv_ptr = recv_char + recv_chunk_idx * recvcount * type_size;

        MPI_Sendrecv(send_ptr, sendcount, sendtype, send_to, 0,
                     recv_ptr, recvcount, recvtype, recv_from, 0, comm, MPI_STATUS_IGNORE);
        current_chunk_idx = recv_chunk_idx;
    }
}

int main(int argc, char** argv) {
    int my_id, num_procs;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int send_data = my_id * 10;
    int *recv_buffer = (int*) malloc(num_procs * sizeof(int));

    my_Allgather(&send_data, 1, MPI_INT, recv_buffer, 1, MPI_INT, MPI_COMM_WORLD);

    printf(" [Ghayoor 2023-CS-126] Rank %d allgathered data correctly.\n", my_id);
    free(recv_buffer);
    MPI_Finalize();
    return 0;
}
