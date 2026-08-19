// Source:  https://mpitutorial.com/tutorials/mpi-send-and-receive/
// Original Author: Wes Kendall
//


#include <iostream>
#include <mpi.h>

int main() {
    int PING_PONG_LIMIT = 10;

    MPI_Init(NULL, NULL);

    int world_rank;
    int world_size;

    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int ping_pong_count = 0;

    int partner_rank = (world_rank + 1) % 2;
    while (ping_pong_count < PING_PONG_LIMIT) {
        if (world_rank == ping_pong_count % 2) {
            // Increment the ping pong count before you send it
            ping_pong_count++;

            // YOUR CODE HERE: Complete the MPI calls below
            // - Add buf, count, datatype and dest
            MPI_Send(&ping_pong_count, 1, MPI_INT, partner_rank, 0, MPI_COMM_WORLD);
            std::cout << world_rank << " sent and incremented ping_pong_count "
                      << ping_pong_count << " to " << partner_rank << std::endl;
        } else {
            // YOUR CODE HERE: Complete the MPI calls below
            // - Add buf, count, datatype and dest
            MPI_Recv(&ping_pong_count, 1, MPI_INT, partner_rank, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            std::cout << world_rank << " received ping_pong_count " << ping_pong_count
                      << " from " << partner_rank << std::endl;
        }
    }

    MPI_Finalize();
}
