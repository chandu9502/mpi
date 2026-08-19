#include <iostream>
#include <mpi.h>
#include <string>
#include <vector>

int main() {
  // Definition of 32 Bavarian Schafkopf cards
  std::vector<std::string> bavarianSchafkopfCards = {
      "Herz König",   "Eichel 10",     "Gras Unter",     "Schellen Sau",
      "Eichel Unter", "Herz 7",        "Gras 7",         "Schellen 9",
      "Herz Sau",     "Eichel 7",      "Schellen König", "Gras 9",
      "Eichel Sau",   "Schellen Ober", "Herz 9",         "Gras Sau",
      "Eichel 9",     "Gras 10",       "Eichel 8",       "Herz 10",
      "Schellen 10",  "Schellen 7",    "Herz 8",         "Gras König",
      "Eichel Ober",  "Schellen 8",    "Gras Ober",      "Herz Ober",
      "Eichel König", "Herz Unter",    "Gras 8",         "Schellen Unter"};

  int numberOfCards = bavarianSchafkopfCards.size();

  // Define target card for search
  std::string targetCard = "Eichel Ober";

  MPI_Comm comm = MPI_COMM_WORLD;
  int nprocs, procno;
  MPI_Init(0, 0);

  MPI_Comm_size(comm, &nprocs);
  MPI_Comm_rank(comm, &procno);

  // Important: process 0 is not special, can also use last process (or any
  // other) for printing messages once.
  if (procno == nprocs - 1) {
    std::cout << "Searching for " << targetCard << std::endl;
  }

  // Exercise:
  // -- Complete the parallel search algorithm looking for the targetCard
  // -- Print the index of the targetCard in the total deck.
  // Important:
  // -- Assume number of processes is a factor of 32 (1, 2, 4, 8, 16, 32)
  // -- The critical part is to think about the distribution of the data
  // in the vector bavarianSchafkopfCards!

  /**** Your contribution here: Define the size and indices for the distributed
   search!  ****/
  int procSize = (numberOfCards/nprocs) ; // How many cards should each process look at?

  int procStartIndex = procno*procSize; // What is the first index in the vector
                           // bavarianSchafkopfCards for this process?
  int procEndIndex =  procStartIndex+procSize;   // What is the last index in the vector
                           // bavarianSchafkopfCards for this process?

  // loop over the vector using the indices
  for (auto i = procStartIndex; i < procEndIndex; ++i) {

    // perform the search and compare the card with the targetCard
    if (bavarianSchafkopfCards[i] == targetCard) {
      // when it matches, print out the index
      std::cout << "Found target card on process " << procno
                << " at global index " << i + 1 << std::endl;
      ;
    }
  }

  // BONUS EXERCISE (for the fast)
  // -- What is happening when the number of processes is not a factor of 32?
  // -- Why is this not a problem in the example above? When would it be?
  // -- Change the implementation, so that any number of processes (<32) can be
  // used
  //    Hint: You need to think about the remainder of the procSize operation.

  MPI_Finalize();
  return 0;
}
