#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Include time.h for time measurement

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

int main()
{
    // Initialize the random number generator with a seed (use time(NULL) for a different seed each time)
    srand(time(NULL));

    // Define the dimensions of the matrices
    int N = 100; // Specify the value of N (e.g., N=5)
    int m = N; // Number of rows in matrix A (m = N)
    int n = 32; // Number of columns in matrix A and rows in matrix B (n = 32)
    int p = N; // Number of columns in matrix B (p = N)
    
    // Define matrices A, B, and C
    float A[m * n]; // Matrix A with dimensions m x n
    float B[n * p]; // Matrix B with dimensions n x p
    float C[m * p]; // Matrix C to store the result with dimensions m x p

    // Generate random matrices A and B
    GenerateRandomMatrix(A, m, n); // Generate random matrix A
    GenerateRandomMatrix(B, n, p); // Generate random matrix B

    // Print the matrices A and B (for demonstration)
    printf("Matrix A:\n");
    PrintMatrix(A, m, n); // Print matrix A

    printf("\nMatrix B:\n");
    PrintMatrix(B, n, p); // Print matrix B

    // Measure the start time
    clock_t start = clock();

    // Perform matrix multiplication and store the result in matrix C
    Matrix_Multiply(A, B, C, m, n, p);

    // Measure the end time
    clock_t end = clock();

    // Print the result matrix C
    printf("\nResult matrix C:\n");
    PrintMatrix(C, m, p); // Print matrix C

    // Calculate the execution time in seconds
    double cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Print the execution time
    printf("\n\n>>>>>>>>>>>>>>>>>>>>>>> [Execution time: %f seconds] <<<<<<<<<<<<<<<<<<<<<<<<<<\n", cpu_time_used);

    // check if matrices A and B are equal
    // if (IsEqual(A, B, m, n))
    // {
    //     printf("\nMatrices A and B are equal.\n");
    // }
    // else
    // {
    //     printf("\nMatrices A and B are not equal.\n");
    // }
    printf("\n\nThe serial version of the program finished successfully.\n\n");
    return 0;
}
