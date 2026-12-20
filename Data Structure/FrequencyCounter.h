// ============================================================
// Fady (Student 2) - Frequency Counter
// Responsibility: Counts character frequencies and implements
//                 the manual Binary Min-Heap (Priority Queue).
// ============================================================
#ifndef FREQUENCY_COUNTER_H
#define FREQUENCY_COUNTER_H

#include <string>
#include "HuffmanNode.h"

// Manual Binary Min-Heap used as a Priority Queue.
// Min-Heap Property: Every parent has freq <= both of its children,
// so heap[0] ALWAYS holds the node with the smallest frequency.
class MinHeap {
private:
    Node* heap[256];    // Fixed array of Node pointers (at most 256 distinct bytes)
    int size;           // Current number of nodes stored in the heap

    // 0-based binary heap index formulas:
    int parent(int i)     { return (i - 1) / 2; }
    int leftChild(int i)  { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }

    void swapNodes(int i, int j); // Swaps two Node pointers in the array
    void heapifyUp(int i);        // Bubbles a node UP after insert()    - O(log K)
    void heapifyDown(int i);      // Pushes a node DOWN after extractMin() - O(log K)

public:
    MinHeap();
    int getSize();                // Returns current number of elements in the heap
    bool isEmpty();               // Returns true if size == 0
    void insert(Node* node);      // Adds a new node and restores min-heap property
    Node* extractMin();           // Removes and returns the node with smallest freq
};

// Counts how many times each byte (0 to 255) appears in 'content'.
// Time Complexity: O(N), where N is the number of bytes in the file.
void countFrequencies(const std::string& content, int freq[256]);

// Creates a leaf Node for every character with freq[i] > 0 and inserts it into 'pq'.
// Always iterates 0..255 in ascending order so compression and decompression
// build the exact same Huffman Tree.
void preparePriorityQueue(int freq[256], MinHeap& pq);

#endif // FREQUENCY_COUNTER_H
