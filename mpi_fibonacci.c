/*
 * Problem 11: MPI Point-to-Point Communication - Fibonacci
 * Lecture: Distributed Computing / MPI (Slide deck)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   Computes Fibonacci numbers using a pipeline of MPI processes.
 *   Process 0 sends the first two values {1,1}. Each subsequent
 *   process receives two consecutive Fibonacci values, computes
 *   the next one, and forwards the pair to the next process.
 *   Demonstrates MPI_Send and MPI_Recv (blocking communication).
 *
 * Compile: mpicc -o mpi_fibonacci mpi_fibonacci.c
 * Run:     mpirun -np 8 ./mpi_fibonacci
 */

#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Status status;
    double msg[2] = {1.0, 1.0};  /* seed: fib(1)=1, fib(2)=1 */

    if (rank > 0) {
        /* Receive two consecutive Fibonacci values from the previous process */
        MPI_Recv(msg, 2, MPI_DOUBLE,
                 rank - 1, 0, MPI_COMM_WORLD, &status);

        /* Compute the next Fibonacci number */
        double next = msg[0] + msg[1];
        printf("Process %d: fib(%d) = %.0f\n", rank, rank + 2, next);

        /* Update the pair to send forward */
        msg[0] = msg[1];
        msg[1] = next;
    }

    /* Forward to the next process (if it exists) */
    if (rank + 1 < size) {
        MPI_Send(msg, 2, MPI_DOUBLE,
                 rank + 1, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
