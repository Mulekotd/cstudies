#ifndef HEAP_H
#define HEAP_H

int leftChildIndex(int index);
int rightChildIndex(int index);
int parentIndex(int index);
void maxSiftDown(int *v, int length, int index);
void maxHeapify(int *v, int length);
void minSiftDown(int *v, int length, int index);
void minHeapify(int *v, int length);

#endif
