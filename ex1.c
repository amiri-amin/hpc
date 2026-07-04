#include <stdio.h>      // include the standard input/output library.
#include <stdlib.h>     // include the standard library for memory allocation and other functions.such as rand(),or constant: RAND_MAX
#include <math.h>       // include the math library for mathematical operations. for example: pow(x,2) = x^2
/*_author_ = "Amin Amiri- tvp372"*/

// function to fill an array with random double values scaled by 'scale', based on the question's instructions.
void random_array(double* array, int size, double scale) {
    for (int i = 0; i < size; i++) {     // loop through each element in the array.
                       
        array[i] = (double)rand() / RAND_MAX * scale; 
        /* generate a random double between 0 and 1,
        by (double)rand() / RAND_MAX
        then scale it by 'scale', and assign it to the array element.*/

        /*in C and C++ programming, RAND_MAX is a constant defined in the <stdlib.h>
        (or <cstdlib> in C++) header file. It represents the maximum value that can 
        be returned by the rand() function, which is used to generate pseudo-random integers.*/
        /*RAND_MAX is implementation-dependent, meaning its value can vary from one system/compiler to another.
        However, it's guaranteed to be at least 32767 (2^15 - 1) in most C/C++ implementations.*/
    }
}

// function to calculate the sum of elements in an array 
double sum(double* array, int size) {
    double sum = 0.0;                  // initialize a variable to store the sum
    for (int i = 0; i < size; i++) {   // loop through each element in the array.
        sum += array[i];               // add the current element's value to the sum.
    }
    return sum;                        // return the calculated final sum.
}

// function to calculate the standard deviation of elements in an array
double stdev(double* array, int size) {
    double mean = sum(array, size) / size; // call the sum function and calculate the mean (averge) of the array elements ,, 

    double sum_of_squared_diff = 0.0;      /*initialize a variable to store the sum of squared differences.
                                            we will define it in the next step, inside the For loop*/

    for (int i = 0; i < size; i++) {       // loop through each element in the array.
        
        sum_of_squared_diff += (array[i] - mean)  * (array[i] - mean) ;/*calculate the squared difference between the current 
                                                                 element and the mean,  then accumulate these squared differences.*/
                                                    // or we can use the pow function: sum_of_squared_diff += pow( (array[i]-mean), 2);
    }
    
    // calculate and return the square root of the variance (sum_of_squared_diff divided by size).
    return sqrt(sum_of_squared_diff / size);
}

// function to smooth an array using a weighted average
void smooth(double* array, int size, double w) {
    double* new_array = malloc(size * sizeof(double)); // allocate memory for a new array to store smoothed values.
                                                       //If size = -1, then the error-handling flag will be raised
    
    // Error-handling
    if (new_array == NULL) {                           // check if memory allocation fails.====>ex: size = -1
    
        printf("Error: Memory allocation failed.\n");        // print an error message and exit the program if allocation fails.
        printf("Hint: Please check the array argument of the smooth function. \n");
        printf("Exiting of the program...\n");
        exit(1); // exit the program with a non-zero status code to indicate an error.
        //in C programming, by convention, a non-zero status code (often 1) is used to indicate that an error has occurred.
    }
    
    // the first and the last elements of the new array remain the same as the original array
    new_array[0] = array[0];
    new_array[size - 1] = array[size - 1];
    
    // apply a weighted average to the elements in between.
    for (int i= 1; i < size -1 ; i++) { //start: i=1, end: size -1
        new_array[i] = array[i]  * w + (array[i-1] + array[i+1]) * (1-w) /2;
    }
    
    // copy the elements from the new array back to the original array
    for (int i = 0; i < size; i++) {
        array[i] = new_array[i];
    }
    
    // free the memory allocated for the new array to avoid memory leaks.
    free(new_array);
}

 //=======================================================[PROGRAM TEST]=======================================================//
int main() {
    int array_size = 10;            // define the size of the array(integer). If array_size = -1, then the error-handling flag will be raised
    double scale = 10.0;            // define the scale for generating random values. double
    double w = 0.75;                // define the weight coefficient for smoothing. double
    int numberOfIterations = 5;     // define number of iteration for smoothing the input (original) array  . integer
    
    // allocate memory for an array of doubles with the specified size ===> size of myArray is equal to array_size * sizeof(double)
    double* myArray = malloc(array_size * sizeof(double));

        // Error-handling
    if (myArray == NULL) {                           // check if memory allocation fails.

        printf("Error: Memory allocation failed.\n");        // print an error message and exit the program if allocation fails.
        printf("Hint: Please check the myArray in the test-section. \n");
        printf("Exiting of the program...\n");
        return 1; // equivallent to exit(1) for error-handling
    }
    // fill the array with random values scaled by the 'scale' argument
    random_array(myArray, array_size, scale);
    
    //show array before applying the functions
    printf("==============[Original Array]================:\n\n");
    for (int i = 0; i < array_size; i++) {
        printf("%.c \t ", myArray[i]);  // print each element of the original myAarray. with the precision of 2 decimal places.
    }
    printf("\nStandard Deviation: %.4f\n\n", stdev(myArray, array_size)); // call stdev function and print the standard deviation of original array
    printf("\n");
    printf("\n\n==============[After smoothing]================:\n\n");
    // smooth the array multiple times and print the results. for numberOfIterations iterations
    for (int i = 0; i < numberOfIterations; i++) {  //i =0 to numberOfIterations-1 for numberOfIterations itterations!
        smooth(myArray, array_size, w);
        printf("Smoothed Array (Iteration %d):\n", i + 1);
        for (int j = 0; j < array_size; j++) {
            printf("%.2f \t", myArray[j]);  // print each element of the smoothed array. with tab space \t
        }
        printf("\nStandard Deviation: %.4f\n\n", stdev(myArray, array_size)); // call stdev function and print the standard deviation.
    }

    // free the memory allocated for the array to avoid memory leaks.
    free(myArray);


    printf("The program finished successfully.\n\n");
    return 0;
}
