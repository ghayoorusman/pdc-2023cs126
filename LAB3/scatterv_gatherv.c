// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int *global_data = NULL;
    int *sendcounts = NULL;
    int *displs = NULL;
    
    int total_elements = 10; // Irregular mapping required

    if (my_id == 0) {
        global_data = (int*)malloc(total_elements * sizeof(int));
        for (int i = 0; i < total_elements; i++) global_data[i] = i * i;
        
        sendcounts = (int*)malloc(num_procs * sizeof(int));
        displs = (int*)malloc(num_procs * sizeof(int));

        int rem = total_elements % num_procs;
        int base = total_elements / num_procs;
        int current_disp = 0;

        // Calculate dynamic displacements for non-uniform chunk boundaries
        for (int i = 0; i < num_procs; i++) {
            sendcounts[i] = base + (i < rem ? 1 : 0);
            displs[i] = current_disp;
            current_disp += sendcounts[i];
        }
    }

    // Determine explicitly our local buffer requirements mathematically
    int local_count;
    if (my_id == 0) {
        local_count = sendcounts[0];
    }
    MPI_Bcast(&local_count, 1, MPI_INT, 0, MPI_COMM_WORLD);
    // Actually, local_count must just be evaluated natively via the exact same routine as root if we didn't broadcast.
    // For simplicity, root broadcasts simply. Wait, my_id sizes differ! We just recalculate:
    int rem = total_elements % num_procs;
    int base = total_elements / num_procs;
    local_count = base + (my_id < rem ? 1 : 0);

    int *local_data = (int*)malloc(local_count * sizeof(int));

    // Scatter irregular capacities using Gatherv topological limits!
    MPI_Scatterv(global_data, sendcounts, displs, MPI_INT, local_data, local_count, MPI_INT, 0, MPI_COMM_WORLD);

    printf(" [Ghayoor 2023-CS-126] Rank %d received locally %d items.\n", my_id, local_count);

    // Repack and Gather the disjoint segments seamlessly
    MPI_Gatherv(local_data, local_count, MPI_INT, global_data, sendcounts, displs, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        free(global_data);
        free(sendcounts);
        free(displs);
    }
    free(local_data);
    
    MPI_Finalize();
    return 0;
}
