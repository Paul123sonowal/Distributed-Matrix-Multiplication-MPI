#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>

// Define matrix size (Keep it relatively small for standard testing)
#define N 4 

void print_matrix(int matrix[N][N], const char* name) {
    printf("%s:\n", name);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char** argv) {
    int rank, size;
    
    // Initialize MPI environment
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Ensure number of processes divides the matrix size evenly for simplicity
    if (N % size != 0) {
        if (rank == 0) {
            printf("Error: Matrix size (%d) must be divisible by number of processes (%d).\n", N, size);
        }
        MPI_Finalize();
        return 1;
    }

    int rows_per_process = N / size;

    int A[N][N], B[N][N], C[N][N];
    int local_A[rows_per_process][N];
    int local_C[rows_per_process][N];

    // Master process (Rank 0) initializes the matrices
    if (rank == 0) {
        printf("--- MPI Distributed Matrix Multiplication ---\n");
        printf("Matrix Size: %dx%d | Processes: %d\n\n", N, N, size);
        
        // Initialize A and B with random values (or hardcode)
        srand(time(NULL));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                A[i][j] = rand() % 10 + 1;
                B[i][j] = rand() % 10 + 1;
            }
        }
        
        print_matrix(A, "Matrix A");
        print_matrix(B, "Matrix B");
    }

    // Broadcast Matrix B to all processes (everyone needs all of B)
    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Scatter rows of Matrix A to all processes
    MPI_Scatter(A, rows_per_process * N, MPI_INT, 
                local_A, rows_per_process * N, MPI_INT, 
                0, MPI_COMM_WORLD);

    // Each process computes its portion of the result matrix C
    for (int i = 0; i < rows_per_process; i++) {
        for (int j = 0; j < N; j++) {
            local_C[i][j] = 0;
            for (int k = 0; k < N; k++) {
                local_C[i][j] += local_A[i][k] * B[k][j];
            }
        }
    }

    // Gather the local results back to the master process
    MPI_Gather(local_C, rows_per_process * N, MPI_INT, 
               C, rows_per_process * N, MPI_INT, 
               0, MPI_COMM_WORLD);

    // Master process prints the final result
    if (rank == 0) {
        print_matrix(C, "Result Matrix C (A * B)");
    }

    // Clean up MPI environment
    MPI_Finalize();
    return 0;
}