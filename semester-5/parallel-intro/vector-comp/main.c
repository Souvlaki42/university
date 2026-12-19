#include <mpi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ενδεικτικά τρεξίματα
// mpicc -o main main.c && mpirun -np 8 ./main

int main(int argc, char **argv) {
  // αρχικοποίηση μεταβλητών
  int rank, size, N;
  char option = '1';

  // αρχικοποίηση του MPI
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  // επαναλήψη του προγράμματος μέχρι να επιλεχθεί η έξοδος
  while (option != '2') {
    if (rank == 0) {
      // Εισαγωγή του μεγέθους του διανύσματος
      printf("Δώσε το μέγεθος του διανύσματος: ");
      scanf("%d", &N);
      while ((getchar()) != '\n')
        ;
    }

    // αποστολή μεγέθους του διανύσματος στα υπόλοιπα ranks
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // δέσμευση μνήμης για τον διανύσμα
    int *array = malloc(N * sizeof(int));
    if (array == NULL) {
      // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
      fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
      MPI_Abort(MPI_COMM_WORLD, 1);
      return 1;
    }

    if (rank == 0) {
      // εισαγωγή των στοιχείων στο διανύσμα
      for (int i = 0; i < N; i++) {
        printf("Δώσε το %dο στοίχειο του διανύσματος: ", i + 1);
        scanf("%d", &array[i]);
        while ((getchar()) != '\n')
          ;
      }
    }

    int comparisons = N - 1; // συνολικός αριθμός ελέγχων ταξινόμησης
    int base = comparisons / size;
    int remainder = comparisons % size; // υπολογισμός υπολοίπου δίαιρεσης των
                                        // ελέγχων με τον αριθμό των ranks

    // υπολογισμός πρώτου στοιχείου στήματος και μεγέθους τμήματος για την
    // διαίρεση του όγκου εργασίας
    int count = base + (rank < remainder);
    int start = rank * base + (rank < remainder ? rank : remainder);

    // αποστολή των στοιχείων του διανύσματος στα υπόλοιπα ranks
    MPI_Scatter(array, N, MPI_INT, 0, MPI_COMM_WORLD);

    // ορισμός υπολογιστικών μεταβλητών
    int sum = 0;
    int min = INT32_MAX;
    int max = INT32_MIN;

    // do the work

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
      int average = sum / N;
      printf("Ελάχιστη τιμή του διανύσματος: %d\n", min);
      printf("Μέγιστη τιμή του διανύσματος: %d\n", max);
      printf("Μέση τιμή του διανύσματος: %d\n", average);
    }

    // αποδέσμευση μνήμης που διανύσματος
    free(array);

    if (rank == 0) {
      do {
        // μενού επιλογών
        printf("1. Συνέχεια\n");
        printf("2. Έξοδος\n");
        printf("Δώστε την επιλογή σας: ");
        option = getchar();
        while ((getchar()) != '\n')
          ;
      } while (
          (option != '1') &&
          (option !=
           '2')); // επανάληψη του μενού επιλογών μέχρι να δοθεί υπαρκή επιλογή

    }
    // αποστολή επιλογής μένου στα υπόλοιπα ranks
    MPI_Bcast(&option, 1, MPI_INT, 0, MPI_COMM_WORLD);
  }

  // τερματισμός MPI
  MPI_Finalize();

  return 0;
}