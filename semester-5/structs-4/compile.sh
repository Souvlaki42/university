#!/usr/bin/env bash

function link-linked() {
  gcc -Wall -Wextra -c libLinked.c -o libLinked.o
  ar rcs libLinked.a libLinked.o
}

link-linked || exit 1
gcc -Wall -Wextra -o main main.c -L./ -l:libLinked.a -I./
./main