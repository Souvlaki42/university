#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  int rank, size, N; // αρχικοποίηση μεταβλητών

  // αρχικοποίηση του MPI
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  for (;;) {
    if (rank == 0) {
      // Εισαγωγή του μεγέθους του πίνακα
      printf("Δώσε το μέγεθος του πίνακα: ");
      scanf("%d", &N);
      while ((getchar()) != '\n')
        ;

      // αποστολή μεγέθους στα υπόλοιπα ranks
      for (int i = 1; i < size; i++) {
        MPI_Send(&N, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
      }
    } else {
      MPI_Recv(&N, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // δέσμευση μνήμης για τον πίνακα
    int *array = malloc(N * sizeof(int));
    if (array == NULL) {
      // τερματισμός σε περίπτωση αποτυχίας δέσμευσης μνήμης
      fprintf(stderr, "Αποτυχία δέσμευσης μνήμης\n");
      MPI_Abort(MPI_COMM_WORLD, 1);
      return 1;
    }

    if (rank == 0) {
      // εισαγωγή των στοιχείων στον πίνακα
      for (int i = 0; i < N; i++) {
        printf("Δώσε το %dο στοίχειο του πίνακα: ", i + 1);
        scanf("%d", &array[i]);
        while ((getchar()) != '\n')
          ;
      }
      // αποστολή των στοιχείων του πίνακα στα υπόλοιπα ranks
      for (int i = 1; i < size; i++) {
        MPI_Send(array, N, MPI_INT, i, 100, MPI_COMM_WORLD);
      }
    } else {
      MPI_Recv(array, N, MPI_INT, 0, 100, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    int who_broke_the_rules = -1;

    int comparisons = N - 1; // συνολικός αριθμός ελέγχων ταξινόμησης
    int base = comparisons / size;
    int remainder = comparisons % size; // υπολογισμός υπολοίπου δίαιρεσης των ελέγχων με τον αριθμό των ranks

    // υπολογισμός πρώτου στοιχείου στήματος και μεγέθους τμήματος για την διαίρεση του όγκου εργασίας
    int count = base + (rank < remainder);
    int start = rank * base + (rank < remainder ? rank : remainder);

    // έλεγχος ταξινόμησης
    for (int i = start; i < start + count; i++) {
      if (array[i] > array[i + 1]) {
        who_broke_the_rules = i;
        break;
      }
    }

    if (rank > 0) {
    // αποστολή αποτελέσματος ελέγχου ταξινόμησης στο rank 0
      MPI_Send(&who_broke_the_rules, 1, MPI_INT, 0, 200, MPI_COMM_WORLD);
    } else {
      int result = who_broke_the_rules;
      for (int i = 1; i < size; i++) {
        MPI_Recv(&who_broke_the_rules, 1, MPI_INT, i, 200, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
        if (result == -1)
          result = who_broke_the_rules;
      }

      // εκτύπωση αποτελέσματος ελέγχου ταξινόμησης
      if (result == -1) {
        printf("Ο πίνακας είναι ταξινομημένος\n");
      } else {
        printf("Ο πίνακας δεν είναι ταξινομημένος επειδή το %d είναι μεγαλύτερο από το %d\n",
               array[result], array[result + 1]);
      }
    }

    // αποδέσμευση της μνήμης του πίνακα
    free(array);

    if (rank == 0) {
      // μενού επιλογών
      printf("1. Συνέχεια\n");
      printf("2. Έξοδος\n");
      printf("Δώστε την επιλογή σας: ");
      char option = getchar();
      while ((getchar()) != '\n')
        ;

      // τερματισμός προγράμματος σε περίπτωση επιλογής εξόδου
      if (option == '2') {
        MPI_Abort(MPI_COMM_WORLD, 0);
        return 0;
      }
    }
  }

  // τερματισμός MPI
  MPI_Finalize();

  return 0;
}