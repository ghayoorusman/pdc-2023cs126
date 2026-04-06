// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    int local_val, global_sum;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    local_val = my_id + 1;

    // Utilize built-in hardware optimized tree hierarchies to aggressively reduce chunks into process 0
    MPI_Reduce(&local_val, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Globally reduced cumulative total_amount: %d\n", global_sum);
    }

    MPI_Finalize();
    return 0;
}
