
#include <stdio.h>
#include <mpi.h>
#include <string.h>

int main(int argc, char **argv)
{
    int rank, size;
    char date[256];
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (size != 4) {
        if (rank == 0)
            fprintf(stderr, "Run with exactly 4 processes.\n");

        MPI_Finalize();
        return 1;
    }
    const char *countries[4] = {
        "Greece", "Cyprus", "Albania", "Turkey"
    };
    
    if (rank == 0) {
      printf("Give date [YYYY-MM-DD]: \n");
      fgets(date, sizeof(date), stdin);
      MPI_Bcast(date, sizeof(date), MPI_CHAR, 0, MPI_COMM_WORLD);
    } else {
    MPI_Recv(date, sizeof(date), MPI_CHAR, 0, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }


    char filename[256];
    snprintf(filename, sizeof(filename),
             "fire/viirs-snpp/2025/viirs-snpp_2025_%s.csv", countries[rank]);
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Rank %d: cannot open %s\n",
                rank, filename);

        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }
    char line[256];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fprintf(stderr, "Rank %d: empty file %s\n",
                rank, filename);

	if (strstr(line, date) != NULL) {
	  printf("%s had a fire on %s\n", countries[rank], date);
	}

        fclose(fp);

        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }
    int count = 0;
    while (fgets(line, sizeof(line), fp) != NULL)
        count++;
    if (ferror(fp)) {
        fprintf(stderr, "Rank %d: error reading %s\n",
                rank, filename);

        fclose(fp);

        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }
    fclose(fp);
    printf("Rank %d: %s %d detections\n",
           rank, countries[rank], count);

    if (rank == 0) {

        int total = count;
	int max_count = count;
        int max_rank = 0;

        for (int source = 1; source < size; source++) {
            int received;
            MPI_Recv(&received, 1, MPI_INT, source, 100,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            total += received;

	    if (received > max_count) {
                max_count = received;
                max_rank = source;
            }
        }
       printf("Total detections: %d\n", total);

        printf("Country with most detections: %s\n",
               countries[max_rank]);

        printf("Detections: %d\n", max_count);

    } else {

       MPI_Send(&count, 1, MPI_INT, 0, 100, MPI_COMM_WORLD);
    }


   MPI_Finalize();

   return 0;
}

