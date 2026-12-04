
#include "static.h"
#include <stdio.h>

DenseArrayError dense_array_push(DenseArray *arr, int item) {
  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_ordered_remove(DenseArray *arr, int index) {
  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_unordered_remove(DenseArray *arr, int index) {
  return DENSE_ARRAY_OK;
}

DenseArrayError dense_array_get(DenseArray *arr, int index, int *out) {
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
