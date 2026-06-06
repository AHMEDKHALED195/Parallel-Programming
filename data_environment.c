/*
 * Problem 8: Data Environment (Private / Firstprivate / Reduction)
 * Lecture: OpenMP Data Environment (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Demonstrates the three most important data-sharing clauses:
 *   - private:      each thread gets its own uninitialised copy.
 *   - firstprivate: each thread gets its own copy initialised from
 *                   the master thread's value.
 *   - reduction:    each thread gets a copy initialised to the
 *                   identity value (0 for +), then all copies are
 *                   combined at the end.
 *
 * Compile: gcc -fopenmp -o data_environment data_environment.c
 * Run:     ./data_environment
 */

#include <stdio.h>
#include <omp.h>

#define N 100

int main() {
    int i;
    double A[N];
    double shared_init = 10.0;  /* used to demonstrate firstprivate */
    double total = 0.0;

    /* Initialise array */
    for (i = 0; i < N; i++) A[i] = (double)(i + 1);

    omp_set_num_threads(4);

    #pragma omp parallel for \
        private(i)           \
        firstprivate(shared_init) \
        reduction(+:total)
    for (i = 0; i < N; i++) {
        /* Each thread has its own copy of shared_init with value 10.0 */
        total += A[i] + shared_init;
    }

    printf("Sum of (A[i] + 10) for i=0..%d = %.0f\n", N - 1, total);
    /* Expected: sum(1..100) + 100*10 = 5050 + 1000 = 6050 */
    printf("Expected                        = 6050\n");

    return 0;
}
