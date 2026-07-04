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

// Function to perform matrix multiplication in a serial manner
// Arguments:
//   A: Input matrix A
//   B: Input matrix B
//   C: Output matrix C (result of multiplication)
//   m: Number of rows in matrix A
//   n: Number of columns in matrix A and rows in matrix B
//   p: Number of columns in matrix B
void Matrix_Multiply(float *A, float *B, float *C, int m, int n, int p)
{
    int i, j, k;

    // Iterate through each row of the result matrix C
    for (i = 0; i < m; i++)
    {
        // Iterate through each column of the result matrix C
        for (j = 0; j < p; j++)
        {
            // Initialize the result element at position (i, j) in matrix C to 0
            C[i * p + j] = 0;

            // Iterate through the elements of the row in matrix A and the column in matrix B
            for (k = 0; k < n; k++)
            {
                // Multiply corresponding elements of A and B and accumulate the result
                C[i * p + j] += A[i * n + k] * B[k * p + j];
            }
        }
    }
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Define the dimensions of the matrices
    int N = 100; // Specify the value of N (e.g., N=5)
    int m = N;    // Number of rows in matrix A (m = N)
    int n = 32;   // Number of columns in matrix A and rows in matrix B (n = 32)
    int p = N;    // Number of columns in matrix B (p = N)

    float *A, *B, *C;

    A = (float *)malloc(m * n * sizeof(float));
    B = (float *)malloc(n * p * sizeof(float));
    C = (float *)malloc(m * p * sizeof(float));

    GenerateRandomMatrix(A, m, n); // Generate random matrix A
    GenerateRandomMatrix(B, n, p); // Generate random matrix B

    // Broadcast matrices A and B to all processes
    MPI_Bcast(A, m * n, MPI_FLOAT, 0, MPI_COMM_WORLD);
    MPI_Bcast(B, n * p, MPI_FLOAT, 0, MPI_COMM_WORLD);

    // Allocate a portion of the result matrix C for each process
    int local_m = m / size;
    float *local_C = (float *)malloc(local_m * p * sizeof(float));


        // ***********************************[start the timer for parallel multiplication]***********************************
    double parallel_start = MPI_Wtime();

    // Perform matrix multiplication on each process
    Matrix_Multiply(A + rank * local_m * n, B, local_C, local_m, n, p);

    // Gather the local results to the root process (Process 0)
    MPI_Gather(local_C, local_m * p, MPI_FLOAT, C, local_m * p, MPI_FLOAT, 0, MPI_COMM_WORLD);


        // ***********************************[end the timer for parallel multiplication]***********************************
    double parallel_end = MPI_Wtime();


    //execution time for parallel part
    if (rank == 0) {
        
        printf("\n\nParallel Multiplication Time: %f seconds\n", parallel_end - parallel_start);
    }


    if (rank == 0) {
        // Process 0 computes the serial multiplication for comparison
        float *C_serial = (float *)malloc(m * p * sizeof(float));
        // ******************************************************[start the timer for serial multiplication]**********************
        double serial_start = MPI_Wtime();
        Matrix_Multiply(A, B, C_serial, m, n, p);

        // ******************************************************[end the timer for serial multiplication]*************************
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
    free(local_C);
    
    
    if (rank == 0){
      printf("\n\nThe program finished successfully.\n\n");
    }
    

    MPI_Finalize();

    return 0;
}
