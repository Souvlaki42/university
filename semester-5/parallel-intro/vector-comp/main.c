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
  int *array = NULL;
  int *sub_array = NULL;
  int *send_counts = NULL;
  int *displacements = NULL;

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

      // δέσμευση μνήμης για τον διανύσμα
      array = malloc(N * sizeof(int));
      if (array == NULL) {
        // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
        fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
      }

      // εισαγωγή των στοιχείων στο διανύσμα
      for (int i = 0; i < N; i++) {
        printf("Δώσε το %dο στοίχειο του διανύσματος: ", i + 1);
        scanf("%d", &array[i]);
        while ((getchar()) != '\n')
          ;
      }
    }

    // υποδιαίρεση διανύσματος
    int comparisons = N - 1; // συνολικός αριθμός ελέγχων ταξινόμησης
    int base = comparisons / size;
    int remainder = comparisons % size; // υπολογισμός υπολοίπου δίαιρεσης των
                                        // ελέγχων με τον αριθμό των ranks

    if (rank == 0) {
      send_counts = malloc(size * sizeof(int));
      if (send_counts == NULL) {
        // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
        fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
      }

      displacements = malloc(size * sizeof(int));
      if (displacements == NULL) {
        // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
        fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
      }

      for (int i = 0; i < size; i++) {
        // υπολογισμός πρώτου στοιχείου στήματος και μεγέθους τμήματος για την
        // διαίρεση του όγκου εργασίας
        send_counts[i] = base + (i < remainder);
        displacements[i] = i * base + (i < remainder ? i : remainder);
      }
    }

    int receive_count = base + rank < remainder;

    sub_array = malloc(receive_count * sizeof(int));
    if (sub_array == NULL) {
      // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
      fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
      MPI_Abort(MPI_COMM_WORLD, 1);
      return 1;
    }

    // αποστολή των στοιχείων του διανύσματος στα υπόλοιπα ranks
    MPI_Scatterv(array, send_counts, displacements, MPI_INT, sub_array,
                 receive_count, MPI_INT, 0, MPI_COMM_WORLD);

    int sub_sum = 0;
    int sub_min = INT32_MAX;
    int sub_max = INT32_MIN;
    for (int i = 0; i < receive_count; i++) {
      if (sub_array[i] < sub_min) sub_min = sub_array[i];
      if (sub_array[i] > sub_max) sub_max = sub_array[i];
      sub_sum += sub_array[i];
    }

    // MPI_Gatherv(const void *sendbuf, int sendcount, MPI_Datatype sendtype, void *recvbuf, const int *recvcounts, const int *displs, MPI_Datatype recvtype, int root, MPI_Comm comm)

    // // do the work
    // if (rank == 0) {
    //   int average = sum / N;
    //   printf("Ελάχιστη τιμή του διανύσματος: %d\n", min);
    //   printf("Μέγιστη τιμή του διανύσματος: %d\n", max);
    //   printf("Μέση τιμή του διανύσματος: %d\n", average);
    // }

    // αποδέσμευση μνήμης που διανύσματος
    if (rank == 0) {
      free(send_counts);
      free(displacements);
      free(array);
    }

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