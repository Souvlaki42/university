#include <stdio.h>
#include <mpi.h>

int main(int argc, char **argv) {
  int rank, size;
  MPI_Init(&argc, &argv);
  char* countries[7] = {"Greece", "Turkey", "Bulgaria", "Cyprus", "Montenegro", "Albania", "Macedonia_Former_Yugoslav_Republic_of"};
  char filename[100];
  char line[256];
  FILE *fileptr;
  
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  int fires = 0;
  sprintf(filename, "viirs-snpp/2025/viirs-snpp_2025_%s.csv", countries[rank]);
  fileptr = fopen(filename, "r");

  if (fileptr == NULL) {
    fprintf(stderr, "File %s not found\n", filename);
    return 1;
  }

  while (fgets(line, sizeof(line), fileptr) != NULL) {
    fires++;
  }
  printf("Country (%d, %d) %s had %d fires in 2025\n", rank, size, countries[rank], fires - 1);
  fclose(fileptr);

  MPI_Finalize();
  return 0;
}
