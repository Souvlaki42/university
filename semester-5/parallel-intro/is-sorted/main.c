#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  int rank, size, N;

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  if (rank == 0) {
    printf("Give size of array: ");
    scanf("%d", &N);
  }

  MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

  int *array = malloc(N * sizeof(int));
  if (array == NULL) {
    fprintf(stderr, "Failed to allocate the array\n");
    MPI_Abort(MPI_COMM_WORLD, 1);
    return 1;
  }

  if (rank == 0) {
    for (int i = 0; i < N; i++) {
      printf("Give array element %d: ", i + 1);
      scanf("%d", &array[i]);
    }
  }

  MPI_Bcast(array, N, MPI_INT, 0, MPI_COMM_WORLD);

  if (rank < N) {
    printf("Array element %d is %d\n", rank + 1, array[rank]);
  }

  free(array);
  MPI_Finalize();

  return 0;
}