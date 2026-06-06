/*
 * Problem 7: Sections Worksharing Construct
 * Lecture: OpenMP Working With Threads (Lecture 2)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Demonstrates the 'sections' worksharing construct which
 *   assigns independent blocks of code to different threads.
 *   Three independent computations are divided across threads.
 *
 * Compile: gcc -fopenmp -o sections_example sections_example.c
 * Run:     ./sections_example
 */

#include <stdio.h>
#include <math.h>
#include <omp.h>

#define SIZE 1000

int main() {
    double result_x = 0.0, result_y = 0.0, result_z = 0.0;
    int i;

    omp_set_num_threads(3);

    #pragma omp parallel sections
    {
        /* Section 1: compute sum of squares */
        #pragma omp section
        {
            for (i = 0; i < SIZE; i++)
                result_x += (double)(i * i);
            printf("Section X (thread %d): sum of squares = %.0f\n",
                   omp_get_thread_num(), result_x);
        }

        /* Section 2: compute sum of square roots */
        #pragma omp section
        {
            for (i = 0; i < SIZE; i++)
                result_y += sqrt((double)i);
            printf("Section Y (thread %d): sum of sqrt    = %.4f\n",
                   omp_get_thread_num(), result_y);
        }

        /* Section 3: compute alternating sum */
        #pragma omp section
        {
            for (i = 0; i < SIZE; i++)
                result_z += (i % 2 == 0) ? (double)i : -(double)i;
            printf("Section Z (thread %d): alternating sum = %.0f\n",
                   omp_get_thread_num(), result_z);
        }
    }

    return 0;
}
