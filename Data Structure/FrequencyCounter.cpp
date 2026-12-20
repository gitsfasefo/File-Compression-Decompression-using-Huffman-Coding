#include "FrequencyCounter.h"

using namespace std;

MinHeap::MinHeap() {
    size = 0;
}

void MinHeap::swapNodes(int i, int j) {
    Node* temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void MinHeap::heapifyUp(int i) {
    while (i > 0 && heap[i]->freq < heap[parent(i)]->freq) {
        swapNodes(i, parent(i));
        i = parent(i);
    }
}

void MinHeap::heapifyDown(int i) {
    while (true) {
        int smallest = i;
        int left = leftChild(i);
        int right = rightChild(i);

        if (left < size && heap[left]->freq < heap[smallest]->freq) {
            smallest = left;
        }
        if (right < size && heap[right]->freq < heap[smallest]->freq) {
            smallest = right;
        }

        if (smallest == i) {
            break;
        }

        swapNodes(i, smallest);
        i = smallest;
    }
}

int MinHeap::getSize() {
    return size;
}

bool MinHeap::isEmpty() {
    return size == 0;
}

void MinHeap::insert(Node* node) {
    if (size >= 256 || node == nullptr) {
        return;
    }
    heap[size] = node;
    heapifyUp(size);
    size++;
}

Node* MinHeap::extractMin() {
    if (size == 0) {
        return nullptr;
    }

    Node* minNode = heap[0];

    size--;
    heap[0] = heap[size];

    heapifyDown(0);

    return minNode;
}

void countFrequencies(const string& content, int freq[256]) {
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    for (int i = 0; i < (int)content.length(); i++) {
        unsigned char byte = (unsigned char)content[i];
        freq[byte]++;
    }
}

void preparePriorityQueue(int freq[256], MinHeap& pq) {
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            pq.insert(new Node((unsigned char)i, freq[i]));
        }
    }
}
