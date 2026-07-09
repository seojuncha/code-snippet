#include "my_math.h"

int main(void) {
  int a = add(1, 3);   // 4
  int b = sub(3, 1);   // 2
  return a + b;        // 6
}

/*
About Library and Linking

1. Create object files
  gcc -c main.c my_arithmetic.c my_compare.c

2. Create a static library(.a)
  ar crs libmymath.a my_arithmetic.o my_compare.o
  ar -t libmymath.a

3. Create an executable with the static library
  gcc main.o -L. -lmymath -o math.out

4. Run it
  ./math.out || echo $?
*/