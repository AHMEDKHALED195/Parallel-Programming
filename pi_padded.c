#include <stdio.h>
#include <omp.h>

static long num_steps = 100000000;
#define PAD         8
#define NUM_THREADS 4

int main() {
    int i, nthreads;
    double pi, step;
    double sum[NUM_THREADS][PAD];

    step = 1.0 / (double) num_steps;
    omp_set_num_threads(NUM_THREADS);

    double start_time = omp_get_wtime();

    #pragma omp parallel
    {
        int id     = omp_get_thread_num();
        int nthrds = omp_get_num_threads();
        double x;
        long j;

        if (id == 0) nthreads = nthrds;

        sum[id][0] = 0.0;
        for (j = id; j < num_steps; j += nthrds) {
            x = (j + 0.5) * step;
            sum[id][0] += 4.0 / (1.0 + x * x);
        }
    }

    pi = 0.0;
    for (i = 0; i < nthreads; i++)
        pi += sum[i][0] * step;

    double elapsed = omp_get_wtime() - start_time;

    printf("Pi (Padded) = %.15f\n", pi);
    printf("Time        = %.4f seconds\n", elapsed);
    printf("Threads     = %d\n", nthreads);

    return 0;
}
