/*
 * Problem 9: MPI Hello World
 * Lecture: Distributed Computing / MPI (Slide deck)
 * Student: Ahmed Khaled Abdullah Mohammed
 *
 * Description:
 *   The minimal MPI program. Every process prints its rank and
 *   the total number of processes, demonstrating the six core
 *   MPI functions: Init, Comm_size, Comm_rank, and Finalize.
 *
 * Compile: mpicc -o mpi_hello mpi_hello.c
 * Run:     mpirun -np 4 ./mpi_hello
 */

#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    int rank, size;

    /* Initialise the MPI execution environment */
    MPI_Init(&argc, &argv);

    /* Get total number of processes */
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Get the rank of this process (0 .. size-1) */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    printf("Hello from process %d out of %d\n", rank, size);

    /* Clean up the MPI environment */
    MPI_Finalize();

    return 0;
}
