// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int local_sum = 0, total_sum = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    // Each node computes a local chunk summation mathematically
    local_sum = my_id * 10;

    if (my_id != 0) {
        // Workers sequentially map their individual chunks into the root
        MPI_Send(&local_sum, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    } else {
        total_sum = local_sum;
        // Root sequentially gathers and aggregates dynamically
        for (int i = 1; i < num_procs; i++) {
            int received_val;
            MPI_Recv(&received_val, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            total_sum += received_val;
        }
        printf(" [Ghayoor 2023-CS-126] Root synthesized sum_val total_amount: %d\n", total_sum);
    }

    MPI_Finalize();
    return 0;
}
