#ifndef FREQUENCY_COUNTER_H
#define FREQUENCY_COUNTER_H

#include <string>
#include "HuffmanNode.h"

class MinHeap {
private:
    Node* heap[256];
    int size;

    int parent(int i)     { return (i - 1) / 2; }
    int leftChild(int i)  { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }

    void swapNodes(int i, int j);
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    MinHeap();
    int getSize();
    bool isEmpty();
    void insert(Node* node);
    Node* extractMin();
};

void countFrequencies(const std::string& content, int freq[256]);

void preparePriorityQueue(int freq[256], MinHeap& pq);

#endif
