#include "dense-array/static.test.c"
#include <stdio.h>

int main(void) {
  printf("Test start...\n\n");

  // insert tests here
  dense_array_test_suite();

  printf("\nAll tests passed.\n");
  return 0;
}
