// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    int my_id, num_procs;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int elements_per_proc = 2;
    int *global_data = NULL;
    
    // Allocate boundaries perfectly mapped across processes mathematically
    if (my_id == 0) {
        global_data = (int*)malloc(num_procs * elements_per_proc * sizeof(int));
        for (int i=0; i < num_procs * elements_per_proc; i++) global_data[i] = i * 2;
    }

    int *local_data = (int*)malloc(elements_per_proc * sizeof(int));

    // Scatter uniformly
    MPI_Scatter(global_data, elements_per_proc, MPI_INT, local_data, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);

    // Apply specific native changes
    for (int i=0; i<elements_per_proc; i++) local_data[i] += 100;

    // Gather back
    MPI_Gather(local_data, elements_per_proc, MPI_INT, global_data, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Root completely gathered manipulated uniform subsets:\n");
        for (int i=0; i < num_procs * elements_per_proc; i++) printf(" [Ghayoor 2023-CS-126] %d ", global_data[i]);
        printf(" [Ghayoor 2023-CS-126] \n");
        free(global_data);
    }
    
    free(local_data);
    MPI_Finalize();
    return 0;
}
