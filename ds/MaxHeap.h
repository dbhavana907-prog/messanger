#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
using namespace std;

template <typename T>
class MaxHeap {
private:
    vector<T> heap;

    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    void push(T val);
    void pop();
    T top();
    bool empty();
};

#endif