#include "heap.h"
#include "../utils/vector.h"

int leftChildIndex(int index) {
  return (index * 2 + 1);
}

int rightChildIndex(int index) {
  return (index * 2 + 2);
}

int parentIndex(int index) {
  if (index > 0)
    return (index - 1) / 2;

  return -1;
}

// Max Heap Structure

void maxSiftDown(int *v, int length, int index) {
  int left = leftChildIndex(index);
  int right = rightChildIndex(index);
  int largest = index;

  if ((left < length) && (v[left] > v[largest]))
    largest = left;

  if ((right < length) && (v[right] > v[largest]))
    largest = right;

  if (largest != index) {
    swap(v, index, largest);
    maxSiftDown(v, length, largest);
  }
}

void maxHeapify(int *v, int length) {
  int last = parentIndex(length - 1);

  for (int i = last; i >= 0; i--)
    maxSiftDown(v, length, i);
}

// Min Heap Structure

void minSiftDown(int *v, int length, int index) {
  int left = leftChildIndex(index);
  int right = rightChildIndex(index);
  int smallest = index;

  if ((left < length) && (v[left] < v[smallest]))
    smallest = left;
  
  if ((right < length) && (v[right] < v[smallest]))
    smallest = right;
  
  if (smallest != index) {
    swap(v, index, smallest);
    minSiftDown(v, length, smallest);
  }
}

void minHeapify(int *v, int length) {
  int last = parentIndex(length - 1);

  for (int i = last; i >= 0; i--)
    minSiftDown(v, length, i);
}
