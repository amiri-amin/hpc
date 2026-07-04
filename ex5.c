#include <stdio.h>

// Function to perform matrix multiplication in a serial manner
// Arguments:
//   A: Input matrix A
//   B: Input matrix B
//   C: Output matrix C (result of multiplication)
//   m: Number of rows in matrix A
//   n: Number of columns in matrix A and rows in matrix B
//   p: Number of columns in matrix B
void Multiply_serial(float *A, float *B, float *C, int m, int n, int p)
{
    int i, j, k;

    // Iterate through each row of matrix A
    for (i = 0; i < m; i++)
    {
        // Iterate through each column of matrix B
        for (j = 0; j < p; j++)
        {
            // Initialize the result element at position (i, j) in matrix C to 0
            C[i * p + j] = 0;

            // Iterate through the elements of the row in A and the column in B
            for (k = 0; k < n; k++)
            {
                // Multiply corresponding elements of A and B and accumulate the result
                C[i * p + j] += A[i * n + k] * B[k * p + j];
            }
        }
    }
}

// Function to check if two matrices are exactly the same
// Arguments:
//   A: Input matrix A
//   B: Input matrix B
//   m: Number of rows in matrices A and B
//   n: Number of columns in matrices A and B
int IsEqual(float *A, float *B, int m, int n)
{
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (A[i * n + j] != B[i * n + j])
            {
                return 0; // Found a discrepancy, return false
            }
        }
    }
    return 1; // Matrices are equal
}

int main()
{
    // Define the dimensions of the matrices
    int m = 2;  // Number of rows in matrices A and B
    int n = 3;  // Number of columns in matrices A and B

    // Define example matrices A and B
    float A[] = {1, 2, 3, 4, 5, 6};  // 2x3 matrix
    float B[] = {1, 2, 3, 4, 5, 6};  // 2x3 matrix

    // Call the IsEqual function to compare matrices A and B
    if (IsEqual(A, B, m, n))
    {
        printf("Matrices A and B are equal.\n");
    }
    else
    {
        printf("Matrices A and B are not equal.\n");
    }

    return 0;
}
