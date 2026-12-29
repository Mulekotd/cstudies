#include "../data_structures/heap.h"
#include "../utils/vector.h"
#include "heapsort.h"

void heapsort(int *v, int length, HeapMode mode) {
    if (mode == HEAP_MIN) {
        minHeapify(v, length);

        for (int i = length - 1; i >= 1; i--) {
            swap(v, i, 0);
            minSiftDown(v, i, 0);
        }
    } else if (mode == HEAP_MAX) {
        maxHeapify(v, length);
        
        for (int i = length - 1; i >= 1; i--) {
            swap(v, i, 0);
            maxSiftDown(v, i, 0);
        }
    }
}
