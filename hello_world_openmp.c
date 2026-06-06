/*
 * Problem 1: Hello World with OpenMP
 * Lecture: OpenMP Basics (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   A basic multithreaded program where each thread prints
 *   its own "hello world" message with its thread ID.
 *
 * Compile: gcc -fopenmp -o hello_openmp hello_world_openmp.c
 * Run:     export OMP_NUM_THREADS=4 && ./hello_openmp
 */

#include <stdio.h>
#include <omp.h>

int main() {
    /* Create a parallel region — each thread runs this block */
    #pragma omp parallel
    {
        /* Get the unique ID of the current thread */
        int id = omp_get_thread_num();

        /* Each thread prints its own hello world */
        printf("hello(%d) ", id);
        printf("world(%d)\n", id);
    }

    return 0;
}
