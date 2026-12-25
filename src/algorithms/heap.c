#include "heap.h"

int iLeftChild(int index) {
  return (index * 2 + 1);
}

int iRightChild(int index) {
  return (index * 2 + 2);
}

int root(int index) {
  if (index > 0) return (index - 1) / 2;
  return -1;
}

void siftDown(int *v, int length, int index) {
  int left = iLeftChild(index);
  int right = iRightChild(index);
  int greater = index;

  if ((left < length) && (v[left] > v[index]))
    greater = left;

  if ((right < length) && (v[right] > v[greater]))
    greater = right;

  if (greater != index) {
    int tmp = v[index];
    v[index] = v[greater];
    v[greater] = tmp;
    siftDown(v, length, greater);
  }
}

void heapfy(int *v, int length) {
  int last = root(length - 1);

  for (int i = last; i >= 0; i--)
    siftDown(v, length, i);
}

void heapsort(int *v, int length) {
  heapfy(v, length);

  for (int i = length - 1; i >= 1; i--) {
    int tmp = v[i];
    v[i] = v[0];
    v[0] = tmp;
    siftDown(v, i, 0);
  }
}
