#include <chrono>
#include <eigen3/Eigen/Dense>
#include <iostream>

int main() {
    const int ROWS = 10000; // Define the number of rows of the matrix
    const int COLS = 10000; // Define the number of columns of the matrix
    double total_time;

    // Define matrix using Eigen and RowMajor order (default is column major)
    Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::ColMajor> matrix(
        ROWS, COLS);

    Eigen::VectorXd vec(COLS);

    auto start = std::chrono::high_resolution_clock::now();

    std::cout << "Generating random matrix" << std::endl;
    // Generate random matrix and vector
    matrix = Eigen::MatrixXd::Random(ROWS, COLS);
    vec = Eigen::VectorXd::Random(COLS);
    // std::cout << "original: \n" << matrix << std::endl;

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::cout << "...done. Time taken: " << duration.count() << " seconds."
              << std::endl;

    Eigen::VectorXd totalRes(ROWS);
    start = std::chrono::high_resolution_clock::now();
    totalRes = matrix * vec;
    end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Calculation of data took: " << elapsed.count() << " seconds"
              << std::endl;

    std::cout << totalRes.count();
    return 0;
}
