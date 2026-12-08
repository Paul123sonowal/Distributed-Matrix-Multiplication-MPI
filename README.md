# Distributed Matrix Multiplication Using MPI in C

This repository contains the assignment for Distributed Matrix Multiplication using Message Passing Interface (MPI) in C.

## How to Compile
You must have an MPI library (like MPICH or OpenMPI) installed. Run the following command in your terminal:
```bash
mpicc mpi_matrix.c -o mpi_matrix

 $ mpicc mpi_matric.c -o mpi_matric
@Paul123sonowal ➜ /workspaces/Distributed-Matrix-Multiplication-MPI (main) $ mpirun -np 4 ./mpi_matric
--- MPI Distributed Matrix Multiplication ---
Matrix Size: 4x4 | Processes: 1

Matrix A:
2       1       8       3
8       1       4       1
8       3       9       5
2       1       6       10

Matrix B:
7       8       2       5
5       3       1       6
10      3       6       7
4       3       8       7

Result Matrix C (A * B):
111     52      77      93
105     82      49      81
181     115     113     156
119     67      121     128

--- MPI Distributed Matrix Multiplication ---
Matrix Size: 4x4 | Processes: 1

Matrix A:
2       1       8       3
8       1       4       1
8       3       9       5
2       1       6       10

Matrix B:
7       8       2       5
5       3       1       6
10      3       6       7
4       3       8       7

Result Matrix C (A * B):
111     52      77      93
105     82      49      81
181     115     113     156
119     67      121     128

--- MPI Distributed Matrix Multiplication ---
Matrix Size: 4x4 | Processes: 1

Matrix A:
2       1       8       3
8       1       4       1
8       3       9       5
2       1       6       10

Matrix B:
7       8       2       5
5       3       1       6
10      3       6       7
4       3       8       7

Result Matrix C (A * B):
111     52      77      93
105     82      49      81
181     115     113     156
119     67      121     128

--- MPI Distributed Matrix Multiplication ---
Matrix Size: 4x4 | Processes: 1

Matrix A:
2       1       8       3
8       1       4       1
8       3       9       5
2       1       6       10

Matrix B:
7       8       2       5
5       3       1       6
10      3       6       7
4       3       8       7

Result Matrix C (A * B):
111     52      77      93
105     82      49      81
181     115     113     156
119     67      121     128

