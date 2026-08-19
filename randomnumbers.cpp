#include <iostream>
#include <mpi.h>

int main() {
    int nprocs, procno;

    MPI_Init(0, 0);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &procno);

    // Print a random number between 0 and 100
    srand(procno * (double)RAND_MAX / nprocs);
    int localRandom = rand() % 100;
    std::cout << localRandom << " from nproc " << procno << std::endl;

    // Task 1: Calculate the sum of all random numbers from all processes and
    // print them (once per process).

    int globalSum, globalSum1= 0;
    // (your code here)
    MPI_Allreduce(&localRandom, &globalSum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    // std::cout<<procno<<" global_sum "<<globalSum<<std::endl;

    // Task 2: Do the same as with Task 1, but only store the sum on process 0.
    MPI_Reduce(&localRandom, &globalSum1, 1, MPI_INT, MPI_SUM,0, MPI_COMM_WORLD);
    // std::cout<<procno<<" global_sum reduce method "<<globalSum1<<std::endl;
    // Task 3: Scale each local random number by the global sum and print the new
    // scaled value on each process. Hint: No further MPI involved.
    double scaledRandom =  static_cast<double>(localRandom)/globalSum;
    // std::cout<<procno<<" scaled global_sum "<<scaledRandom<<std::endl;


    // Task 4: Sum all scaled values on proc 0 and print it. Then, check if the
    // sum is equal to 1 and if not, print a message to stderr (not stdout!).
    // Hint: reduce
    double sumScaled = 0;
    MPI_Reduce(&scaledRandom, &sumScaled, 1, MPI_DOUBLE, MPI_SUM,0, MPI_COMM_WORLD);
    std::cout<<procno<<" sumScaled "<<sumScaled<<std::endl;
    if (sumScaled != 1) {
        std::cerr << "stdout!" << std::endl;
    }
    // (your code here)

    MPI_Finalize();
    return 0;
}
