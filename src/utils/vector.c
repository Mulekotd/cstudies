#include "vector.h"

void swap(int *v, int i, int j) {
  int tmp = v[i];
  v[i] = v[j];
  v[j] = tmp;
}
