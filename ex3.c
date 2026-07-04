#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
/*__author__ = "Amin Amiri - tvp372"*/
#define NUM_THREADS 100  //the number of threads
#define MAX_TRIES 10    // the maximum number of tries to find prime numbers
#define MAXVAL 99999999999999999   //the upper limit of prime numbers
#define NUM_VALUES 16 // specify the total number of random primes to generate

pthread_mutex_t mutex; // mutex to protect the shared data
pthread_cond_t cond;   // condition variable to synchronize threads

unsigned long long primes[NUM_VALUES]; // global array to store primes
int primes_found = 0; // counter for the number of primes found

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

void* generate_prime(void* arg) {
    int thread_id = *((int*)arg);

    srand(time(NULL) + thread_id); // seed for random number generator


    pthread_mutex_lock(&mutex); /*lock the mutex to protect shared data. I put the whole for loop iside the pthread_mutex_lock
                                in this way we can cotrol accesibility to prime_found memory location*/ 
    for (int i = 0; i < MAX_TRIES; i++) {
        unsigned long long random_number = (unsigned long long)rand() * RAND_MAX * RAND_MAX * RAND_MAX * RAND_MAX;
        random_number %= MAXVAL; // adjust range of random_number with respect to MAXVAL
        random_number++; // adjust range of random_number from 1 to MAXVAL

        if (is_prime(random_number)) {
            //pthread_mutex_lock(&mutex); // lock the mutex to protect shared data
            primes[primes_found++] = random_number; // store the prime in the global array
            if (primes_found == NUM_VALUES) {
                pthread_cond_signal(&cond); // signal the master thread that the required number of primes is found
            }
            //pthread_mutex_unlock(&mutex); // unlock the mutex
            //pthread_exit(NULL); // exit the thread
        }
    }
    pthread_mutex_unlock(&mutex); // unlock the mutex

    //pthread_exit(NULL); // exit the thread if no prime is found
    return NULL;
}

int main() {
    clock_t start_time = clock();   // start timing

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL); // initialize the mutex
    pthread_cond_init(&cond, NULL); // initialize the condition variable

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, generate_prime, &thread_ids[i]) != 0) {
            perror("Error creating thread. Exiting program (first flag)...");  //error handling
            exit(1);
        }
    }

    pthread_mutex_lock(&mutex); // lock the mutex
    while (primes_found < NUM_VALUES) {
        pthread_cond_wait(&cond, &mutex); // wait for the required number of primes
    }
    pthread_mutex_unlock(&mutex); // unlock the mutex

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_cancel(threads[i]) != 0) {
            perror("Error canceling thread. Exiting program (second flag)...");   //error handling
            exit(1);
        }
    }

    for (int i = 0; i < primes_found; i++) {
        printf("Prime %d: %llu\n", i + 1, primes[i]);
    }


    clock_t end_time = clock(); // stop timing
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    printf("\nThe number of threads: %d \n", NUM_THREADS);
    printf("\nExecution time: %.6f seconds\n", elapsed_time);
    printf("\nThe program was successfully finished.\n");


    pthread_mutex_destroy(&mutex); // destroy the mutex
    pthread_cond_destroy(&cond); // destroy the condition variable


    return 0;
}
