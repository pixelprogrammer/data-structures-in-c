#include "static.h"
#include <stdio.h>

// helper function to validate the index of the array
static inline DenseArrayError validate_index(const DenseArray *arr, int index) {
  if (arr == NULL) {
    return DENSE_ARRAY_ERROR_UNINITIALIZED;
  }

  if (index >= DENSE_ARRAY_CAPACITY || index < 0) {
    return DENSE_ARRAY_ERROR_OUT_OF_BOUNDS;
  }

  if (arr->size == 0 || index >= arr->size) {
    return DENSE_ARRAY_ERROR_NOT_EXIST;
  }

  return DENSE_ARRAY_OK;
}

DenseArray dense_array_init() {
  DenseArray arr = {0};
  return arr;
}

DenseArrayError dense_array_push(DenseArray *arr, int item) {
  if (arr == NULL) {
    return DENSE_ARRAY_ERROR_UNINITIALIZED;
  }

  if (arr->size >= DENSE_ARRAY_CAPACITY) {
    return DENSE_ARRAY_ERROR_OVER_CAPACITY;
  }

  arr->items[arr->size++] = item;

  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_ordered_remove(DenseArray *arr, int index) {
  DenseArrayError err = validate_index(arr, index);
  if (err != DENSE_ARRAY_OK) {
    return err;
  }

  for (int i = index; i < arr->size - 1; i++) {
    arr->items[i] = arr->items[i + 1];
  }

  arr->size--;
  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_unordered_remove(DenseArray *arr, int index) {
  DenseArrayError err = validate_index(arr, index);
  if (err != DENSE_ARRAY_OK) {
    return err;
  }

  if (index + 1 < arr->size) {
    arr->items[index] = arr->items[arr->size - 1];
  }

  arr->size--;

  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_get(DenseArray *arr, int index, int *out) {
  DenseArrayError err = validate_index(arr, index);
  if (err != DENSE_ARRAY_OK) {
    return err;
  }

  if (out == NULL) {
    return DENSE_ARRAY_ERROR_OUT_UNINITIALIZED;
  }

  *out = arr->items[index];

  return DENSE_ARRAY_OK;
}

char *dense_array_error_to_string(DenseArrayError err) {
  switch (err) {
  case DENSE_ARRAY_OK:
    return "OK";
  case DENSE_ARRAY_ERROR_UNINITIALIZED:
    return "Dense array is uninitialized";
  case DENSE_ARRAY_ERROR_OUT_OF_BOUNDS:
    return "Index is out of bounds for dense array";
  case DENSE_ARRAY_ERROR_OVER_CAPACITY:
    return "Dense array is at max capacity";
  case DENSE_ARRAY_ERROR_NOT_EXIST:
    return "No item found in dense array";
  case DENSE_ARRAY_ERROR_EMPTY:
    return "Dense array is empty";
  default:
    return "Unknown error for dense array";
  }
}
