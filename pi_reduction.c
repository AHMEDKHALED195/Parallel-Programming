/*
 * Problem 5: Pi Calculation using Parallel For + Reduction
 * Lecture: OpenMP Parallel Loops (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   The cleanest parallel Pi program. The 'parallel for' directive
 *   distributes loop iterations across threads, and the 'reduction'
 *   clause automatically creates per-thread private copies of 'sum',
 *   then combines them at the end — all in a single pragma line.
 *   Minimum code change from the serial version.
 *
 * Compile: gcc -fopenmp -o pi_reduction pi_reduction.c
 * Run:     ./pi_reduction
 */

#include <stdio.h>
#include <omp.h>

static long num_steps = 100000000;
#define NUM_THREADS 4

int main() {
    int i;
    double x, pi, sum = 0.0, step;

    step = 1.0 / (double) num_steps;
    omp_set_num_threads(NUM_THREADS);

    double start_time = omp_get_wtime();

    /* i is private by default; x is explicitly private;
       sum uses reduction to safely accumulate across threads */
    #pragma omp parallel for private(x) reduction(+:sum)
    for (i = 0; i < num_steps; i++) {
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    pi = step * sum;

    double elapsed = omp_get_wtime() - start_time;

    printf("Pi (Reduction) = %.15f\n", pi);
    printf("Time           = %.4f seconds\n", elapsed);
    printf("Threads        = %d\n", NUM_THREADS);

    return 0;
}
