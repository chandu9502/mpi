/****************************************************************
****
 **** This program file is part of the book
 **** `Parallel programming for Science and Engineering'
 **** by Victor Eijkhout, eijkhout@tacc.utexas.edu
 ****
 **** copyright Victor Eijkhout 2012-9
 ****
 **** MPI Exercise for the use of Comm_rank/size
 ****
 **** Adapted by Christoph Schober 2024-05
 ****
 ****************************************************************/

#include <iostream>
#include <mpi.h>

int main() {
    MPI_Comm comm = MPI_COMM_WORLD;
    int nprocs, procno;

    MPI_Init(0, 0);

    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &procno);
    // Exercise part 1:
    // -- Use the routine
    //    MPI_Comm_size and MPI_Comm_rank

    /**** Your code here ****/

    // -- Let each processor print out a message like
    //    "Hello from process 7 out of 12"
    //    reporting its number and the total number.
    //
    std::cout<<"Hello from "<<procno<<" out of "<<nprocs<<" processes"<<std::endl;
    /**** Your code here ****/

    // Exercise part 2:
    // -- let only processs zero print out
    //    "There are 16 processes"
    //    reporting only the total number
    //
    if (procno == 0) {
        std::cout << "Hello World! from " <<procno<< std::endl;
    }

    /**** Your code here ****/

    MPI_Finalize();
    return 0;
}
