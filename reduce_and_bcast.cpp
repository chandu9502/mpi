#include <iostream>
#include <mpi.h>
int main() {
    MPI_Comm comm = MPI_COMM_WORLD;
    int nprocs, procno;

    MPI_Init(0, 0);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &procno);

    int sumProcNo = -1;

    MPI_Reduce(&procno, &sumProcNo, 1, MPI_INT, MPI_SUM, 0, comm);

    std::cout << "Before Bcast: Hello from " << procno << ". Sum is " << sumProcNo
              << std::endl;

    // Exercise for broadcasting the results to all nodes without using allreduce
    // -- Implement the MPI_Bcast call to share the result from proc 0

    MPI_Bcast(&sumProcNo, 1, MPI_INT, 0, comm);

    std::cout << "After Bcast: Hello from " << procno << ". Sum is " << sumProcNo
              << std::endl;

    MPI_Finalize();
    return 0;
}
