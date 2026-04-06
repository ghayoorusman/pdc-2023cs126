// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>

void tree_reduce(int *local_val, int *global_val, int root, MPI_Comm comm) {
    int my_id, num_procs;
    MPI_Comm_rank(comm, &my_id);
    MPI_Comm_size(comm, &num_procs);

    int current_sum = *local_val;
    for (int step = 1; step < num_procs; step *= 2) {
        if (my_id % (2 * step) == 0) {
            int sender = my_id + step;
            if (sender < num_procs) {
                int temp;
                MPI_Recv(&temp, 1, MPI_INT, sender, 0, comm, MPI_STATUS_IGNORE);
                current_sum += temp;
            }
        } else if (my_id % (2 * step) == step) {
            int target = my_id - step;
            MPI_Send(&current_sum, 1, MPI_INT, target, 0, comm);
            break;
        }
    }
    
    if (my_id == root) *global_val = current_sum;
}

int main(int argc, char** argv) {
    int my_id;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);

    int local_val = my_id + 1;
    int global_sum = 0;

    tree_reduce(&local_val, &global_sum, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Manual binary tree reduction resulted in: %d\n", global_sum);
    }

    MPI_Finalize();
    return 0;
}
