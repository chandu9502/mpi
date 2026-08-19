#include <iostream>
#include <mpi.h>
#include <random>
#include <vector>

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int world_size;
  MPI_Comm_size(MPI_COMM_WORLD, &world_size);
  if (world_size != 2) {
    std::cerr << "Must use two processes for this example" << std::endl;
    MPI_Abort(MPI_COMM_WORLD, 1);
  }
  int world_rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

  int number_amount;
  if (world_rank == 0) {
    const int MAX_NUMBERS = 100;
    std::vector<int> numbers(MAX_NUMBERS);

    // Pick a random amount of integers to send to process one
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, MAX_NUMBERS);

    number_amount = dis(gen);

    MPI_Send(numbers.data(), number_amount, MPI_INT, 1, 0, MPI_COMM_WORLD);
    std::cout << "0 sent " << number_amount << " numbers to 1" << std::endl;
  } else if (world_rank == 1) {
    MPI_Status status;

    // Probe for an incoming message from process zero
    MPI_Probe(0, 0, MPI_COMM_WORLD, &status);

    // When probe returns, the status object has the size and other
    // attributes of the incoming message. Get the size of the message.
    MPI_Get_count(&status, MPI_INT, &number_amount);

    // Allocate a buffer just big enough to hold the incoming numbers
    std::vector<int> number_buf(number_amount);

    // YOUR CODE HERE: Provide the correct value for SOURCE
    // Now receive the message with the allocated buffer
    MPI_Recv(number_buf.data(), number_amount, MPI_INT, 0, 0,
             MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    std::cout << "1 dynamically received " << number_amount
              << " numbers from 0." << std::endl;
  }
  MPI_Finalize();
}
