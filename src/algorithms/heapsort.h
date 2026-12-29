#ifndef HEAPSORT_H
#define HEAPSORT_H

typedef enum {
    HEAP_MIN,
    HEAP_MAX
} HeapMode;

void heapsort(int *v, int length, HeapMode mode);

#endif
