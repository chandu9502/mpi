#include <iostream>
#include <mpi.h>
#include <vector>

#include <random>
#include <vector>

std::vector<double> createRandomDoublesVector(int length) {
    std::vector<double> randomDoubles(length);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0, 1);

    for (double &value : randomDoubles) {
        value = dis(gen);
    }

    return randomDoubles;
}

int main() {

    int elements_per_proc = 5000;

    MPI_Comm comm = MPI_COMM_WORLD;
    int nprocs, procno;

    MPI_Init(0, 0);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &procno);

    // Setup a large vector containing random doubles
    // Construct it in a slightly cheating way to have divisable total and
    // avoid using MPI_Scatterv routines (for now!).
    std::vector<double> myRandomDoubles(elements_per_proc * nprocs);

    // only populate the full vector on rank 0
    if (0 == procno) {
        myRandomDoubles = createRandomDoublesVector(elements_per_proc * nprocs);
    }

    // define local vector on all processes with correct size
    std::vector<double> localVec(elements_per_proc);

    // Exercise 1
    // -- Distribute the vector to all processes
    // Hint: To use a std::vector in MPI-calls, you have to use vec.data() instead
    // of &vec
    MPI_Scatter(myRandomDoubles.data(),elements_per_proc,MPI_DOUBLE,localVec.data(),elements_per_proc,MPI_DOUBLE,0,comm);
    /**** Your code here ****/

    // Exercise 2
    // -- Calculate the sum of the local elements on each process
    double localResult = 0;
    for (double val : localVec) {
        localResult += val;
    }

    std::cout << "[" << procno << "] Local sum is " << localResult << std::endl;

    // Exercise 3
    // -- Collect all local results and print the total sum on the last
    // process

    double globalSum = 0;

    MPI_Reduce(
        &localResult,
        &globalSum,
        1,
        MPI_DOUBLE,
        MPI_SUM,
        nprocs - 1,
        comm
    );

    // Print total sum on the last process
    if (procno == nprocs - 1) {
        std::cout << "[" << procno << "] Global sum on last process is " << globalSum << std::endl;
    }

    MPI_Finalize();
    return 0;
}
