#ifndef DENSE_ARRAY_TEST_IMPLEMENTATION
#define DENSE_ARRAY_TEST_IMPLEMENTATION

#include "static.h"
#include <assert.h>
#include <stdio.h>

static void test_dense_array_push(void) {
  DenseArray a = dense_array_init();

  assert(dense_array_push(&a, 10) == DENSE_ARRAY_OK);
  assert(dense_array_push(&a, 20) == DENSE_ARRAY_OK);

  assert(a.size == 2);
  assert(a.items[0] == 10);
  assert(a.items[1] == 20);
}

static void test_dense_array_push_when_full(void) {
  DenseArray a = dense_array_init();

  for (int i = 0; i < DENSE_ARRAY_CAPACITY; i++) {
    assert(dense_array_push(&a, i) == DENSE_ARRAY_OK);
  }
  assert(a.size == DENSE_ARRAY_CAPACITY);

  assert(dense_array_push(&a, 999) == DENSE_ARRAY_ERROR_OVER_CAPACITY);
  assert(a.size == DENSE_ARRAY_CAPACITY);
}

static void test_dense_array_unordered_remove_last(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  assert(dense_array_unordered_remove(&a, 2) == DENSE_ARRAY_OK);
  assert(a.size == 2);
  assert(a.items[0] == 10);
  assert(a.items[1] == 20);
}

static void test_dense_array_unordered_remove_middle(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  // removing index 0 swaps in the last item (30) to fill the gap
  assert(dense_array_unordered_remove(&a, 0) == DENSE_ARRAY_OK);
  assert(a.size == 2);
  assert(a.items[0] == 30);
  assert(a.items[1] == 20);
}

static void test_dense_array_unordered_remove_not_exist(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);

  assert(dense_array_unordered_remove(&a, 5) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(a.size == 1);
}

static void test_dense_array_unordered_remove_empty(void) {
  DenseArray a = dense_array_init();

  assert(dense_array_unordered_remove(&a, 0) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(a.size == 0);
}

static void test_dense_array_unordered_remove_negative_index(void) {
  DenseArray a = dense_array_init();

  assert(dense_array_unordered_remove(&a, -1) ==
         DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);
  assert(a.size == 0);

  dense_array_push(&a, 5);
  assert(dense_array_unordered_remove(&a, -1) ==
         DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);

  assert(a.size == 1);
}

static void test_dense_array_ordered_remove_last(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  assert(dense_array_ordered_remove(&a, 2) == DENSE_ARRAY_OK);
  assert(a.size == 2);
  assert(a.items[0] == 10);
  assert(a.items[1] == 20);
}

static void test_dense_array_ordered_remove_middle(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  // removing index 0 shifts everything left, preserving order
  assert(dense_array_ordered_remove(&a, 0) == DENSE_ARRAY_OK);
  assert(a.size == 2);
  assert(a.items[0] == 20);
  assert(a.items[1] == 30);
}

static void test_dense_array_ordered_remove_not_exist(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);

  assert(dense_array_ordered_remove(&a, 5) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(a.size == 1);
}

static void test_dense_array_ordered_remove_empty(void) {
  DenseArray a = dense_array_init();

  assert(dense_array_ordered_remove(&a, 0) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(a.size == 0);
}

static void test_dense_array_ordered_remove_negative_index(void) {
  DenseArray a = dense_array_init();

  assert(dense_array_ordered_remove(&a, -1) == DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);
  assert(a.size == 0);

  dense_array_push(&a, 5);
  assert(dense_array_ordered_remove(&a, -1) == DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);

  assert(a.size == 1);
}

static void test_dense_array_get_first(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  int out = 0;
  assert(dense_array_get(&a, 0, &out) == DENSE_ARRAY_OK);
  assert(out == 10);
  assert(a.size == 3);
}

static void test_dense_array_get_middle(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  int out = 0;
  assert(dense_array_get(&a, 1, &out) == DENSE_ARRAY_OK);
  assert(out == 20);
  assert(a.size == 3);
}

static void test_dense_array_get_last(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);
  dense_array_push(&a, 30);

  int out = 0;
  assert(dense_array_get(&a, 2, &out) == DENSE_ARRAY_OK);
  assert(out == 30);
  assert(a.size == 3);
}

static void test_dense_array_get_full(void) {
  DenseArray a = dense_array_init();
  for (int i = 0; i < DENSE_ARRAY_CAPACITY; i++) {
    dense_array_push(&a, i * 2);
  }

  int out = -1;
  assert(dense_array_get(&a, DENSE_ARRAY_CAPACITY - 1, &out) == DENSE_ARRAY_OK);
  assert(out == (DENSE_ARRAY_CAPACITY - 1) * 2);
}

static void test_dense_array_get_does_not_modify_array(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);
  dense_array_push(&a, 20);

  int out = 0;
  assert(dense_array_get(&a, 1, &out) == DENSE_ARRAY_OK);
  assert(a.size == 2);
  assert(a.items[0] == 10);
  assert(a.items[1] == 20);
}

static void test_dense_array_get_not_exist(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);

  int out = -1;
  assert(dense_array_get(&a, 1, &out) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(out == -1);
  assert(a.size == 1);
}

static void test_dense_array_get_empty(void) {
  DenseArray a = dense_array_init();

  int out = -1;
  assert(dense_array_get(&a, 0, &out) == DENSE_ARRAY_ERROR_NOT_EXIST);
  assert(out == -1);
  assert(a.size == 0);
}

static void test_dense_array_get_negative_index(void) {
  DenseArray a = dense_array_init();
  dense_array_push(&a, 10);

  int out = -1;
  assert(dense_array_get(&a, -1, &out) == DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);
  assert(out == -1);
  assert(a.size == 1);
}

static void test_dense_array_get_over_capacity_index(void) {
  DenseArray a = dense_array_init();
  for (int i = 0; i < DENSE_ARRAY_CAPACITY; i++) {
    dense_array_push(&a, i);
  }

  int out = -1;
  assert(dense_array_get(&a, DENSE_ARRAY_CAPACITY, &out) ==
         DENSE_ARRAY_ERROR_OUT_OF_BOUNDS);
  assert(out == -1);
  assert(a.size == DENSE_ARRAY_CAPACITY);
}

static void test_dense_array_get_null_array(void) {
  int out = -1;
  assert(dense_array_get(NULL, 0, &out) == DENSE_ARRAY_ERROR_UNINITIALIZED);
  assert(out == -1);
}

void dense_array_test_suite(void) {
  test_dense_array_push();
  test_dense_array_push_when_full();
  test_dense_array_unordered_remove_last();
  test_dense_array_unordered_remove_middle();
  test_dense_array_unordered_remove_not_exist();
  test_dense_array_unordered_remove_negative_index();
  test_dense_array_unordered_remove_empty();
  test_dense_array_ordered_remove_last();
  test_dense_array_ordered_remove_middle();
  test_dense_array_ordered_remove_not_exist();
  test_dense_array_ordered_remove_empty();
  test_dense_array_ordered_remove_negative_index();
  test_dense_array_get_first();
  test_dense_array_get_middle();
  test_dense_array_get_last();
  test_dense_array_get_full();
  test_dense_array_get_does_not_modify_array();
  test_dense_array_get_not_exist();
  test_dense_array_get_empty();
  test_dense_array_get_negative_index();
  test_dense_array_get_over_capacity_index();
  test_dense_array_get_null_array();

  printf("dense-array (static): all tests passed\n");
}

#endif
