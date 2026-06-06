/*
 * Problem 4: Pi Calculation using Critical Section
 * Lecture: OpenMP Synchronization (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Computes Pi using a local scalar accumulator per thread
 *   (no array at all), then uses a 'critical' section to
 *   safely add each thread's partial sum into the global pi.
 *   This completely eliminates false sharing without needing padding.
 *
 * Compile: gcc -fopenmp -o pi_critical pi_critical.c
 * Run:     ./pi_critical
 */

#include <stdio.h>
#include <omp.h>

static long num_steps = 100000000;
#define NUM_THREADS 4

int main() {
    int nthreads;
    double pi = 0.0, step;

    step = 1.0 / (double) num_steps;
    omp_set_num_threads(NUM_THREADS);

    double start_time = omp_get_wtime();

    #pragma omp parallel
    {
        int i;
        int id     = omp_get_thread_num();
        int nthrds = omp_get_num_threads();
        double x, sum = 0.0;

        if (id == 0) nthreads = nthrds;

        /* Each thread accumulates into its own local scalar */
        for (i = id; i < num_steps; i += nthrds) {
            x = (i + 0.5) * step;
            sum += 4.0 / (1.0 + x * x);
        }

        /* Only one thread at a time can add to pi */
        #pragma omp critical
        pi += sum * step;
    }

    double elapsed = omp_get_wtime() - start_time;

    printf("Pi (Critical) = %.15f\n", pi);
    printf("Time          = %.4f seconds\n", elapsed);
    printf("Threads       = %d\n", nthreads);

    return 0;
}
