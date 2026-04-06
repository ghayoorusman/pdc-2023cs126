// Developed by Ghayoor (2023-CS-126) - Advanced PDC Portfolio
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define N 4 

int main(int argc, char** argv) {
    int my_id, num_procs;
    MPI_Init(&argc, &argv);
    
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int *matrix = NULL;
    int *vector = (int*)malloc(N * sizeof(int));
    int *local_matrix = (int*)malloc((N / num_procs) * N * sizeof(int));
    int *local_result = (int*)malloc((N / num_procs) * sizeof(int));
    int *global_result = NULL;

    if (my_id == 0) {
        matrix = (int*)malloc(N * N * sizeof(int));
        global_result = (int*)malloc(N * sizeof(int));
        
        for (int i=0; i < N*N; i++) matrix[i] = i + 1;
        for (int i=0; i < N; i++) vector[i] = 1; 
    }

    // Broadcast the full 1D Vector globally first!
    MPI_Bcast(vector, N, MPI_INT, 0, MPI_COMM_WORLD);

    // Scatter the heavy multidimensional matrix geometrically across nodes
    MPI_Scatter(matrix, (N / num_procs) * N, MPI_INT, local_matrix, (N / num_procs) * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Multiply natively locally mapped chunks
    for (int i = 0; i < (N / num_procs); i++) {
        local_result[i] = 0;
        for (int j = 0; j < N; j++) {
            local_result[i] += local_matrix[i * N + j] * vector[j];
        }
    }

    // Collect the resulting multiplication products fully bounded into process 0
    MPI_Gather(local_result, N / num_procs, MPI_INT, global_result, N / num_procs, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        printf(" [Ghayoor 2023-CS-126] Root combined aggregated matrix calculations:\n");
        for (int i=0; i<N; i++) printf(" [Ghayoor 2023-CS-126] %d ", global_result[i]);
        printf(" [Ghayoor 2023-CS-126] \n");
        free(matrix);
        free(global_result);
    }

    free(vector);
    free(local_matrix);
    free(local_result);

    MPI_Finalize();
    return 0;
}
