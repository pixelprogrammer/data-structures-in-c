#ifndef H_STATIC_DENSE_ARRAY_INCLUDE
#define H_STATIC_DENSE_ARRAY_INCLUDE

#define DENSE_ARRAY_CAPACITY 10

typedef struct {
  int items[DENSE_ARRAY_CAPACITY];
  int size;
} DenseArray;

typedef enum {
  DENSE_ARRAY_OK,
  DENSE_ARRAY_ERROR_UNINITIALIZED,
  DENSE_ARRAY_ERROR_OUT_OF_BOUNDS,
  DENSE_ARRAY_ERROR_OVER_CAPACITY,
  DENSE_ARRAY_ERROR_NOT_EXIST,
  DENSE_ARRAY_ERROR_EMPTY,
  DENSE_ARRAY_ERROR_OUT_UNINITIALIZED
} DenseArrayError;

DenseArray dense_array_init();
DenseArrayError dense_array_push(DenseArray *arr, int item);
DenseArrayError dense_array_ordered_remove(DenseArray *arr, int index);
DenseArrayError dense_array_unordered_remove(DenseArray *arr, int index);
DenseArrayError dense_array_get(DenseArray *arr, int index, int *out);
char *dense_array_error_to_string(DenseArrayError err);

#endif
