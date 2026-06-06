/*
 * Problem 6: Barrier and Master Synchronization
 * Lecture: OpenMP Synchronization (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Demonstrates explicit barrier synchronization and the master
 *   directive. All threads compute their portion of array A,
 *   then wait at the barrier before any thread reads from A.
 *   The master thread prints a summary after all threads finish.
 *
 * Compile: gcc -fopenmp -o barrier_sync barrier_sync.c
 * Run:     ./barrier_sync
 */

#include <stdio.h>
#include <omp.h>

#define N 8

int main() {
    double A[N], B[N];

    omp_set_num_threads(4);

    #pragma omp parallel shared(A, B)
    {
        int id = omp_get_thread_num();

        /* Phase 1: each thread fills its portion of A */
        A[id]     = (double)(id * id);
        A[id + 4] = (double)((id + 4) * (id + 4));

        printf("Thread %d computed A[%d]=%.0f and A[%d]=%.0f\n",
               id, id, A[id], id+4, A[id+4]);

        /* Barrier: wait until ALL threads have written A */
        #pragma omp barrier

        /* Phase 2: now it is safe to read any element of A */
        B[id]     = A[id] + A[N - 1 - id];
        B[id + 4] = A[id + 4] + A[N - 5 - id];

        /* Only the master thread prints the final result */
        #pragma omp master
        {
            int k;
            printf("\n--- Master thread summary ---\n");
            for (k = 0; k < N; k++)
                printf("B[%d] = %.0f\n", k, B[k]);
        }
    }

    return 0;
}
