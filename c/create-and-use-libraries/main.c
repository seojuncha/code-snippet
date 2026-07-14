#include "my_math.h"

int main(void) {
  int a = add(1, 3);   // 4
  int b = sub(3, 1);   // 2
  return a + b;        // 6
}

/*
How to create Static Library.
1. Create object files
  gcc -c my_arithmetic.c my_compare.c
  gcc -c main.c

2. Create a static library(.a)
  ar crs libmymath.a my_arithmetic.o my_compare.o
  ar -t libmymath.a

3. Linking; Create an executable with the static library
  gcc main.o -L./libs -lmymath -o math.out

4. Run it
  $ ./math.out || echo $?
  6

How to create Dynamic Library.
1. Create object files
  gcc -c my_arithmetic.c my_compare.c -fPIC
  gcc -c main.c

2. Create a dynamic library(.so)
  gcc -shared my_arithmetic.o my_compare.o -o libmymath.so

3. Linking; Create an executable with the dynamic library
  gcc main.o -L./libs/dyn -lmymath -o math.out

4. Run it
  $ LD_LIBRARY_PATH=./libs/dyn ./math.out || echo $?
  6

THINGS
- Change the library name without the lib prefix
  : Try it. The compiler produces an error and a fix hint.
  : gcc main.o -L./libs -lmmm -o try.out   -> gcc main.o -L./libs -l:mmm.a -o try.out
- Rerversing relocatable files and compare them
- no -fPIC options for relocatable object files, create a shared library.
  : gcc -shared objs/my_arithmetic.o objs/my_compare.o -o libs/dyn/libtrymymath.so
  : gcc main.o -L./libs/dyn -ltrymymath -o try_dyn.out
  : LD_LIBRARY_PATH=./libs/dyn ./try_dyn.out || echo $?
    6    # works!
*/