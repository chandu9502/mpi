//
// Created by Chandra Kanth Pogula on 10-08-2026.
//
#include<mpi.h>
#include<iostream>

int main() {
    int nproc, procno, global_sum = 0, reduce_sum = 0, max=0;
    MPI_Comm comm = MPI_COMM_WORLD;

    MPI_Init(0, 0);
    MPI_Comm_size(comm, &nproc);
    MPI_Comm_rank(comm, &procno);
    // std::cout << "no. of process "<<nproc<<"rank "<<rank<< std::endl;

    //all_reduce
    int local_val = (procno+1)*10;
    MPI_Reduce(&local_val, &reduce_sum, 1, MPI_INT, MPI_SUM, 0, comm);//add rank
    MPI_Allreduce(&local_val, &global_sum, 1, MPI_INT, MPI_SUM, comm);
    if (nproc >= 4) {
        MPI_Reduce(&local_val, &max, 1, MPI_INT, MPI_MAX, 3, comm);
    }
    std::cout <<"process no "<<procno<<" global_sum "<<global_sum<<" reduce_sum "
    << reduce_sum<< std::endl;
    std::cout<<max<<std::endl;
    MPI_Finalize();
    return 0;
}