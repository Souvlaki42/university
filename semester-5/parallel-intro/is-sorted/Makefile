all:
	mpicc -I/usr/include/mpich-x86_64 -ggdb -Wall -Wextra main.c -L/usr/lib64/mpich/lib -lmpi -o main

run: all
	mpirun -np 8 ./main