#include "MaxHeap.h"

template <typename T>
void MaxHeap<T>::heapifyUp(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p] < heap[i]) {
            swap(heap[p], heap[i]);
            i = p;
        } else break;
    }
}

template <typename T>
void MaxHeap<T>::heapifyDown(int i) {
    int n = heap.size();

    while (true) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;

        if (l < n && heap[l] > heap[largest]) largest = l;
        if (r < n && heap[r] > heap[largest]) largest = r;

        if (largest == i) break;

        swap(heap[i], heap[largest]);
        i = largest;
    }
}

template <typename T>
void MaxHeap<T>::push(T val) {
    heap.push_back(val);
    heapifyUp(heap.size() - 1);
}

template <typename T>
void MaxHeap<T>::pop() {
    if (heap.empty()) return;

    heap[0] = heap.back();
    heap.pop_back();
    heapifyDown(0);
}

template <typename T>
T MaxHeap<T>::top() {
    return heap[0];
}

template <typename T>
bool MaxHeap<T>::empty() {
    return heap.empty();
}