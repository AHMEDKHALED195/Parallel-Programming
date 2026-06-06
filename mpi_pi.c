/*
 * Problem 10: Pi Calculation with MPI Bcast + Reduce
 * Lecture: Distributed Computing / MPI (Slide deck)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Computes Pi by numerical integration distributed across MPI
 *   processes. Process 0 reads the number of intervals and
 *   broadcasts it to all other processes. Each process computes
 *   its partial sum (cyclic distribution). MPI_Reduce collects
 *   all partial results back to process 0, which prints the answer.
 *
 * Compile: mpicc -o mpi_pi mpi_pi.c -lm
 * Run:     mpirun -np 4 ./mpi_pi
 */

#include <mpi.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char *argv[]) {
    int n, myid, numprocs, i;
    double PI25DT = 3.141592653589793238462643;
    double mypi, pi, h, sum, x;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);

    /* Use a fixed number of intervals for reproducibility */
    n = 1000000;

    /* Broadcast n from process 0 to all others */
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    h   = 1.0 / (double) n;
    sum = 0.0;

    /* Each process handles every numprocs-th rectangle (cyclic) */
    for (i = myid + 1; i <= n; i += numprocs) {
        x    = h * ((double)i - 0.5);
        sum += 4.0 / (1.0 + x * x);
    }
    mypi = h * sum;

    /* Sum all partial results into pi on process 0 */
    MPI_Reduce(&mypi, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (myid == 0) {
        printf("Pi (MPI Reduce, %d procs) = %.15f\n", numprocs, pi);
        printf("Error                      = %.15f\n", fabs(pi - PI25DT));
    }

    MPI_Finalize();
    return 0;
}
