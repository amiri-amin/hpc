#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>  //this is used in the is_prime function
#include <time.h>    //this is used for generating:  unsigned long long random_number
#include <math.h>

#define NUM_THREADS 100
#define MAX_TRIES 10
#define MAXVAL 99999999999999999    //MAXVAL is defined based on instructions

// function to check if a number is prime based on 6k +/- 1 optimization.

/*Note: The "6k +/- 1 optimization" is a technique used in primality testing to quickly eliminate many numbers as non-prime.
 It's based on the observation that apart from 2 and 3, all prime numbers are either of the form 6k - 1 or 6k + 1,
  where k is a positive integer. This means that prime numbers can be expressed as:
6k - 1
6k + 1*/

bool is_prime(unsigned long long n) {
    if (n <= 1) return false; // 1 and below are not prime
    if (n <= 3) return true;  // 2 and 3 are prime
    if (n % 2 == 0 || n % 3 == 0) return false; // even numbers and multiples of 3 are not prime

    // check for primality using a 6k +/- 1 optimization
    for (unsigned long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false; // if divisible ===> not prime
    }

    return true; // if no factors found, the number is prime
}

// thread function
void* generate_prime(void* arg) {
    int thread_id = *((int*)arg);   //cast arg, with type void to int

    /*reducing the likelihood of two threads generating the same sequence of random numbers if they start at the same time*/
    srand(time(NULL) + thread_id); // seed for random number generator

    for (int i = 0; i < MAX_TRIES; i++) {

        // generate a random number in the desired range
        unsigned long long random_number = (unsigned long long)rand() * RAND_MAX* RAND_MAX* RAND_MAX* RAND_MAX ;
        random_number %= MAXVAL; // adjust range of random_number with respect MAXVAL
        random_number++;

        if (is_prime(random_number)) {
            printf("Thread %d found a prime: %llu\n", thread_id, random_number);
            pthread_exit(NULL); // exit the thread after finding a prime
        }
    }

    printf("Thread %d did not find a prime after %d tries.\n", thread_id, MAX_TRIES);
    pthread_exit(NULL);   // exit the thread if no prime is found
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS]; // array to store threads
    int thread_ids[NUM_THREADS];    // array to store thread IDs
    
    // create and start threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i; // assign a unique thread ID

        //error handling
        if (pthread_create(&threads[i], NULL, generate_prime, &thread_ids[i]) != 0) {
            perror("Error creating thread. Exiting program...");
            exit(1);
        }
    }
    
    // wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        //error handling
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Error joining thread. Exiting program...");
            exit(1);
        }
    }
    printf("\nThe program was successfully finished.\n\n");
    return 0;
}
