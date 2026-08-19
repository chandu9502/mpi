#include <iostream>
#include <mpi.h>
int main() {
    MPI_Comm comm = MPI_COMM_WORLD;
    int nprocs, procno;

    MPI_Init(0, 0);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &procno);

    int sumProcNo = -1;
    int allSumProcNo = -1;
    int root = nprocs - 1;
    int val = procno+1;
    MPI_Reduce(&val, &sumProcNo, 1, MPI_INT, MPI_PROD, root, comm);
    MPI_Allreduce(&procno, &allSumProcNo, 1, MPI_INT, MPI_SUM, comm);

    std::cout << "Hello from " << procno << ". Sum is " << sumProcNo
              << ". And allreduce result is " << allSumProcNo << std::endl;

    MPI_Finalize();
    return 0;
}
