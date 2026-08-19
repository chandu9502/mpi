
#include <iostream>
#include <mpi.h>
#include <vector>

// Define a simple matrix and vector for multiplication
std::vector<std::vector<double>> create_matrix(int n_rows, int n_cols) {
    std::vector<std::vector<double>> matrix(
        n_rows,
        std::vector<double>(n_cols, 1.0)); // Example: all elements are 1.0
    return matrix;
}

std::vector<double> create_vector(int n_cols) {
    return std::vector<double>(n_cols, 1.0); // Example: all elements are 1.0
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm comm = MPI_COMM_WORLD;
    int world_rank, world_size;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int n_rows = 20;
    int n_cols = 4;

    std::vector<std::vector<double>> matrix;
    std::vector<double> vec = create_vector(n_cols);
    std::vector<double> local_result;

    if (world_rank == 0) {
        matrix = create_matrix(n_rows, n_cols);
    }

    int rows_per_proc = n_rows / world_size;
    int remainder = n_rows % world_size;
    if (remainder != 0) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    std::cout << "Proc " << world_rank << " | " << rows_per_proc << " rows."
              << std::endl;

    std::vector<std::vector<double>> local_matrix(rows_per_proc,
                                                  std::vector<double>(n_cols));

    // YOUR CODE HERE: Replace SENDCOUNT and RECVCOUNT with the right amount
    // of items being send via MPI.
    MPI_Scatter(matrix.data(), rows_per_proc*n_cols, MPI_DOUBLE, local_matrix.data(),
                rows_per_proc*n_cols, MPI_DOUBLE, 0, comm);
    MPI_Finalize();
    return 0;
}
