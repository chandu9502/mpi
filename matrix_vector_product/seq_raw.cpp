#include <chrono>
#include <iostream>
#include <Eigen/Dense>

int main() {
    const int ROWS = 10000;
    const int COLS = 10000;

    // Row-major matrix definition
    using RowMajorMatrixXd = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
    RowMajorMatrixXd matrix(ROWS, COLS);
    Eigen::VectorXd vec(COLS);

    // 1. In-place random generation
    auto start = std::chrono::high_resolution_clock::now();
    std::cout << "Generating random matrix and vector...\n";

    matrix.setRandom();
    vec.setRandom();

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "...done in " << duration.count() << " seconds.\n";

    // 2. Matrix-Vector Multiplication (Vectorized & zero-initialized)
    start = std::chrono::high_resolution_clock::now();

    // Replaces the uninitialized loop with optimized SIMD multiplication
    Eigen::VectorXd totalRes = matrix * vec;

    end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << "Calculation took: " << elapsed.count() << " seconds.\n";
    std::cout << "Result vector size: " << totalRes.size() << "\n";
    std::cout << "First 5 elements:\n" << totalRes.head(5) << "\n";

    return 0;
}