#include <stdio.h>          // include standard input/output library
#include <stdlib.h>         // include standard library
#include <math.h>           // include math library for sqrt function
#include <omp.h>            // include OpenMP library for parallel processing
#include <time.h>           // include time library for measuring execution time
/*__author__ = "Amin Amiri - tvp372"*/

// function to get the current wall time in seconds with nanosecond precision
double get_wall_time() {
    struct timespec time;                        // define a structure for holding time information
    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0) { // get the current time and store it in 'time' struct
        return 0;                                  // if an error occurs, return 0
    }
    return (double)time.tv_sec + (double)time.tv_nsec * 1e-9; //calculate and return the time in seconds. conversion "nano sec" to "sec"
}

//  function to generate random values in the array
void random_array(double* array, int size, double scale) {
    for (int i = 0; i < size; i++) {
        array[i] = (double)rand() / RAND_MAX * scale; // generate random value and store it in the array
    }
}

// function to compute the sum of an array
double sum(double* array, int size) {
    double sum = 0.0;  // initialize sum
    #pragma omp parallel for reduction(+:sum)   //  parallel for loop to sum array elements. apply reduction+ on sum variable
    for (int i = 0; i < size; i++) {
        sum += array[i];  // add the element to the sum
    }
    return sum;  //return the total sum
}

//  function to compute the standard deviation of an array
double stdev(double* array, int size) {
    double mean = sum(array, size) / size; // calculate the mean of the array
    double sum_of_squared_diff = 0.0;     // initialize the sum of squared differences
    #pragma omp parallel for reduction(+:sum_of_squared_diff) /*parallel for loop to compute sum of squared differences.
                                                                apply reduction+ on sum_of_squared_diff variable*/
                                                              
    for (int i = 0; i < size; i++) {
        sum_of_squared_diff += (array[i] - mean) * (array[i] - mean); // calculate squared differences. equivallent to (x[i]-mean)^2
    }
    return sqrt(sum_of_squared_diff / size); // return the standard deviation
}

// function to perform smoothing on an array
void smooth(double* array, int size, double w) {
    double* new_array = malloc(size * sizeof(double)); // allocate memory for a new array. based on the homework4's instructions
    //error handling
    if (new_array == NULL) { // check for memory allocation failure
        printf("Error: Memory allocation failed.\n"); // print an error message
        printf("Exiting the program...\n");
        exit(1); // exit the program with an error code
    }
    new_array[0] = array[0];            // boundary condition for the new array. first element
    new_array[size - 1] = array[size-1]; // boundary condition for the new array. last element

    #pragma omp parallel for // parallel for loop to perform the smoothing operation
    for (int i = 1; i <size - 1; i++) {
        new_array[i] =  array[i] *  w + (array[i-1] + array[i+ 1])  * (1 - w) / 2; // smoothing operation
    }

    #pragma omp parallel for // parallel for loop to copy the new array back to the original array
    for (int i = 0; i < size; i++) {
        array[i] = new_array[i];
    }

    free(new_array); // free the memory allocated for the new array
}

int main() {

    long array_size = 10000000000L;    // size of the array
    
    double scale = 10.0;   // scale for generating random values
    double w = 0.75;       // smoothing weight
    int numberOfIterations = 5; // number of smoothing iterations
    
    double* myArray = malloc(array_size * sizeof(double)); // allocate memory for the array

    //error handling
    if (myArray == NULL) { // check for memory allocation failure
        printf("Error: Memory allocation failed.\n"); // print an error message
        printf("Exiting the program...\n");
        return 1; // exit the program with an error code
    }
    
    random_array(myArray, array_size, scale); // generate random values for the array

    printf("==============[Original Array]================:\n\n");
    printf("Array size: %ld \n", array_size);

    //Note: to prevent interference I converted this section to a comment. because printing the long-size array is very time-consuming.

    // for (int i = 0; i < array_size; i++) {
    //     printf("%.2f \t", myArray[i]); // print the original array
    // }
    printf("\nStandard Deviation: %.4f\n\n", stdev(myArray, array_size)); // print the standard deviation
    printf("\n");

    printf("\n==============[After smoothing]================:\n\n");
    
    double start_time = get_wall_time(); // start the clock
    
    for (int i = 0; i < numberOfIterations; i++) {
        smooth(myArray, array_size, w); // perform smoothing on the array
        printf("Smoothed Array (Iteration %d):\n", i + 1);
        //Note: to prevent interference I converted this section to a comment. because printing the long-size array is very time-consuming.

        // for (int j = 0; j < array_size; j++) {
        //     printf("%.2f \t", myArray[j]); // print the smoothed array
        // }
        printf("\nStandard Deviation: %.4f\n\n", stdev(myArray, array_size)); // print the standard deviation
    }
    
    double end_time = get_wall_time(); // end the clock
    double execution_time = end_time - start_time; // calculate execution time
    
    // print the execution time with 6 decimals
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> Execution Time: %.6f seconds <<<<<<<<<<<<<<<<<<<<<<<<<<<\n", execution_time); 

    free(myArray); // free the memory allocated for the array

    printf("\n\nThe program finished successfully.\n\n");
    return 0; // exit the program with a success code
}
