#!/usr/bin/env bash

function link-linked() {
  gcc -Wall -Wextra -g -c libLinked.c -o libLinked.o
  ar rcs libLinked.a libLinked.o
}

link-linked || exit 1
gcc -Wall -Wextra -g -o main main.c -L./ -l:libLinked.a -I./
./main