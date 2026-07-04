#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

// Function to generate a random matrix of size rows x cols
void GenerateRandomMatrix(float *matrix, int rows, int cols)
{
    // Iterate through the rows of the matrix
    for (int i = 0; i < rows; i++)
    {
        // Iterate through the columns of the matrix
        for (int j = 0; j < cols; j++)
        {
            // Generate a random number between 0 and 1 and store it in the matrix
            matrix[i * cols + j] = (float)rand() / RAND_MAX;
        }
    }
}

// Function to print a matrix
void PrintMatrix(float *matrix, int rows, int cols)
{
    // Iterate through the rows of the matrix
    for (int i = 0; i < rows; i++)
    {
        // Iterate through the columns of the matrix
        for (int j = 0; j < cols; j++)
        {
            // Print the elements of the matrix
            printf("%f\t", matrix[i * cols + j]);
        }
        // Print a newline to move to the next row
        printf("\n");
    }
}

// Function to check if two matrices are exactly the same
int IsEqual(float *A, float *B, int m, int n)
{
    // Iterate through the rows of the matrices
    for (int i = 0; i < m; i++)
    {
        // Iterate through the columns of the matrices
        for (int j = 0; j < n; j++)
        {
            // Check if the elements of matrices A and B at the same position are not equal
            if (A[i * n + j] != B[i * n + j])
            {
                // If a discrepancy is found, return 0 (false)
                return 0; // Matrices A and B are not equal
            }
        }
    }
    // If no discrepancies are found, return 1 (true)
    return 1; // Matrices A and B are equal
}

// Function to perform local matrix multiplication
void Local_Matrix_Multiply(float *local_A, float *local_B, float *local_C, int local_m, int local_n, int local_p)
{
    int i, j, k;

    // Perform local matrix multiplication
    for (i = 0; i < local_m; i++)
    {
        for (j = 0; j < local_p; j++)
        {
            local_C[i * local_p + j] = 0;

            for (k = 0; k < local_n; k++)
            {
                local_C[i * local_p + j] += local_A[i * local_n + k] * local_B[k * local_p + j];
            }
        }
    }
}

// Function to perform matrix multiplication in a parallel manner using MPI collective communications
void Matrix_Multiply(float *A, float *B, float *C, int m, int n, int p, MPI_Comm comm)
{
    int rank, size;

    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &size);

    // Determine local sizes
    int local_m = m / size;
    int local_n = n;
    int local_p = p;
    
    // Allocate memory for local matrices
    float *local_A = (float *)malloc(local_m * local_n * sizeof(float));
    float *local_B = (float *)malloc(local_n * local_p * sizeof(float));
    float *local_C = (float *)malloc(local_m * local_p * sizeof(float));

    // Scatter matrix A to all processes
    MPI_Scatter(A, local_m * local_n, MPI_FLOAT, local_A, local_m * local_n, MPI_FLOAT, 0, comm);

    // Broadcast matrix B to all processes
    MPI_Bcast(B, local_n * local_p, MPI_FLOAT, 0, comm);

    // Perform local matrix multiplication
    Local_Matrix_Multiply(local_A, local_B, local_C, local_m, local_n, local_p);

    // Gather the local results to the root process (Process 0)
    MPI_Gather(local_C, local_m * local_p, MPI_FLOAT, C, local_m * local_p, MPI_FLOAT, 0, comm);

    // Free local memory
    free(local_A);
    free(local_B);
    free(local_C);
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Define the dimensions of the matrices
    int N = 200; // Specify the value of N (e.g., N=5)
    int m = N;    // Number of rows in matrix A (m = N)
    int n = 32;   // Number of columns in matrix A and rows in matrix B (n = 32)
    int p = N;    // Number of columns in matrix B (p = N)

    float *A, *B, *C;

    A = (float *)malloc(m * n * sizeof(float));
    B = (float *)malloc(n * p * sizeof(float));
    C = (float *)malloc(m * p * sizeof(float));

    if (rank == 0) {
        GenerateRandomMatrix(A, m, n); // Generate random matrix A on the root process
        GenerateRandomMatrix(B, n, p); // Generate random matrix B on the root process
    }
    
            // ***********************************[start the timer for parallel multiplication]***********************************
    double parallel_start = MPI_Wtime();
    // Perform matrix multiplication using MPI collective communications
    Matrix_Multiply(A, B, C, m, n, p, MPI_COMM_WORLD);
    
            // ***********************************[end the timer for parallel multiplication]***********************************
    double parallel_end = MPI_Wtime();
    
        //execution time for parallel part
    if (rank == 0) {
        
        printf("\n\nParallel Multiplication Time: %f seconds\n", parallel_end - parallel_start);
    }
    

    if (rank == 0) {
        // Process 0 computes the serial multiplication for comparison
        float *C_serial = (float *)malloc(m * p * sizeof(float));

        // Start the timer for serial multiplication
        double serial_start = MPI_Wtime();

        // Call the serial multiplication function here
        Matrix_Multiply(A, B, C_serial, m, n, p, MPI_COMM_SELF);

        // End the timer for serial multiplication
        double serial_end = MPI_Wtime();
        printf("Serial Multiplication Time: %f seconds\n", serial_end - serial_start);

        // Check if C and C_serial are equal
        if (IsEqual(C, C_serial, m, p)) {
            printf("Matrices C and C_serial are equal.\n");
        } else {
            printf("Matrices C and C_serial are not equal.\n");
        }

        // Free memory
        free(C_serial);
    }

    free(A);
    free(B);
    free(C);
    
    if (rank == 0) {
      printf("\n\nThe program finished successfully.\n\n");
    }

    MPI_Finalize();

    return 0;
}
