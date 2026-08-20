#include <iostream>
#include <vector>
#include <mpi.h>
#include <Eigen/Dense>

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);

  MPI_Comm comm = MPI_COMM_WORLD;
  int world_rank, world_size;
  MPI_Comm_rank(comm, &world_rank);
  MPI_Comm_size(comm, &world_size);

  const int ROWS = 10351;
  const int COLS = 7542;
  double total_time = MPI_Wtime();

  // 1. Data Distribution Setup
  std::vector<int> proc_rows(world_size);
  std::vector<int> proc_counts(world_size);
  std::vector<int> displacements(world_size);

  int base_rows = ROWS / world_size;
  int extra_rows = ROWS % world_size;

  for (int i = 0; i < world_size; ++i) {
    int rows_for_proc = base_rows + (i == world_size - 1 ? extra_rows : 0);
    proc_rows[i] = rows_for_proc;
    proc_counts[i] = rows_for_proc * COLS;
  }

  displacements[0] = 0;
  for (int i = 1; i < world_size; ++i) {
    displacements[i] = displacements[i - 1] + proc_counts[i - 1];
  }

  // 2. Memory Allocation
  // Full matrix is only allocated on root to save memory on worker ranks
  using RowMajorMatrixXd = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
  RowMajorMatrixXd matrix;
  Eigen::VectorXd vec(COLS);
  RowMajorMatrixXd localMatrix(proc_rows[world_rank], COLS);

  if (world_rank == 0) {
    matrix.resize(ROWS, COLS);
    double starttime = MPI_Wtime();

    // In-place random generation to preserve RowMajor order
    matrix.setRandom();
    vec.setRandom();

    std::cout << "Generated matrix (" << ROWS << "x" << COLS
              << ") in " << MPI_Wtime() - starttime << "s\n";
  }

  // 3. Broadcast Vector & Scatter Matrix Rows
  double starttime = MPI_Wtime();
  MPI_Bcast(vec.data(), vec.size(), MPI_DOUBLE, 0, comm);
  MPI_Scatterv(matrix.data(), proc_counts.data(), displacements.data(),
               MPI_DOUBLE, localMatrix.data(), proc_counts[world_rank],
               MPI_DOUBLE, 0, comm);

  std::cout << "Rank " << world_rank << ": Data distribution took "
            << MPI_Wtime() - starttime << "s\n";

  // 4. Local Matrix-Vector Multiplication
  starttime = MPI_Wtime();
  // Vectorized GEMV (replaces uninitialized loop bug)
  Eigen::VectorXd res = localMatrix * vec;

  std::cout << "Rank " << world_rank << ": Calculation took "
            << MPI_Wtime() - starttime << "s\n";

  // 5. Gather Results to Root
  starttime = MPI_Wtime();
  Eigen::VectorXd totalRes;
  if (world_rank == 0) {
    totalRes.resize(ROWS);
  }

  std::vector<int> result_displacements(world_size);
  result_displacements[0] = 0;
  for (int i = 1; i < world_size; ++i) {
    result_displacements[i] = result_displacements[i - 1] + proc_rows[i - 1];
  }

  MPI_Gatherv(res.data(), res.size(), MPI_DOUBLE,
              totalRes.data(), proc_rows.data(), result_displacements.data(),
              MPI_DOUBLE, 0, comm);

  std::cout << "Rank " << world_rank << ": Gathering took "
            << MPI_Wtime() - starttime << "s | Total: "
            << MPI_Wtime() - total_time << "s\n";

  MPI_Finalize();
  return 0;
}