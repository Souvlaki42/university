#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  int rank, size, N;

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  for (;;) {
    if (rank == 0) {
      printf("Give size of array: ");
      scanf("%d", &N);
      while ((getchar()) != '\n')
        ;
      for (int i = 1; i < size; i++) {
        MPI_Send(&N, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
      }
    } else {
      MPI_Recv(&N, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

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
        while ((getchar()) != '\n')
          ;
      }
      for (int i = 1; i < size; i++) {
        MPI_Send(array, N, MPI_INT, i, 100, MPI_COMM_WORLD);
      }
    } else {
      MPI_Recv(array, N, MPI_INT, 0, 100, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    int who_broke_the_rules = -1;

    int comparisons = N - 1;
    int base = comparisons / size;
    int remainder = comparisons % size;

    /* Give the first `remainder` ranks one extra comparison. */
    int count = base + (rank < remainder);
    int start = rank * base + (rank < remainder ? rank : remainder);

    for (int i = start; i < start + count; i++) {
      if (array[i] > array[i + 1]) {
        who_broke_the_rules = i;
        break;
      }
    }

    if (rank > 0) {
      MPI_Send(&who_broke_the_rules, 1, MPI_INT, 0, 200, MPI_COMM_WORLD);
    } else {
      int result = who_broke_the_rules;
      for (int i = 1; i < size; i++) {
        MPI_Recv(&who_broke_the_rules, 1, MPI_INT, i, 200, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
        if (result == -1)
          result = who_broke_the_rules;
      }

      if (result == -1) {
        printf("The array is sorted\n");
      } else {
        printf("The array is not sorted because %d is greater than %d\n",
               array[result], array[result + 1]);
      }
    }

    free(array);

    if (rank == 0) {
      printf("1. Συνέχεια\n");
      printf("2. Έξοδος\n");
      printf("Δώστε την επιλογή σας: ");
      char option = getchar();
      while ((getchar()) != '\n')
        ;

      if (option == '2') {
        MPI_Abort(MPI_COMM_WORLD, 0);
        return 0;
      }
    }
  }

  MPI_Finalize();

  return 0;
}