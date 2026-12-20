// ============================================================
// Fady (Student 2) - Frequency Counter
// ============================================================
#include "FrequencyCounter.h"

using namespace std;

// Constructor: starts with an empty heap.
MinHeap::MinHeap() {
    size = 0;
}

// Helper function to swap two elements in the heap array.
void MinHeap::swapNodes(int i, int j) {
    Node* temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

// Moves a newly inserted node UP the tree until its parent has a smaller
// or equal frequency (restores the Min-Heap property).
void MinHeap::heapifyUp(int i) {
    while (i > 0 && heap[i]->freq < heap[parent(i)]->freq) {
        swapNodes(i, parent(i));
        i = parent(i);
    }
}

// Moves the root node DOWN the tree by swapping it with its smallest child
// until it is smaller than or equal to both children.
void MinHeap::heapifyDown(int i) {
    while (true) {
        int smallest = i;
        int left = leftChild(i);
        int right = rightChild(i);

        // Check if left child exists and has a smaller frequency
        if (left < size && heap[left]->freq < heap[smallest]->freq) {
            smallest = left;
        }
        // Check if right child exists and has an even smaller frequency
        if (right < size && heap[right]->freq < heap[smallest]->freq) {
            smallest = right;
        }

        // If current node is already the smallest, heap property is satisfied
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

// Inserts a node at the end of the heap array and sifts it up.
void MinHeap::insert(Node* node) {
    if (size >= 256 || node == nullptr) {
        return;
    }
    heap[size] = node;
    heapifyUp(size);
    size++;
}

// Removes and returns the minimum node (always at index 0).
Node* MinHeap::extractMin() {
    if (size == 0) {
        return nullptr;
    }

    // Save the minimum node from the root
    Node* minNode = heap[0];

    // Move the last node in the array to the root and shrink heap size
    size--;
    heap[0] = heap[size];

    // Push the new root down to its proper position
    heapifyDown(0);

    return minNode;
}

// Counts occurrences of each byte (0-255) in the file content.
void countFrequencies(const string& content, int freq[256]) {
    // Initialize all 256 counts to 0
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    // Increment count for each byte in the file
    for (int i = 0; i < (int)content.length(); i++) {
        unsigned char byte = (unsigned char)content[i];
        freq[byte]++;
    }
}

// Inserts one leaf Node into the MinHeap for every character that appears at least once.
void preparePriorityQueue(int freq[256], MinHeap& pq) {
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            pq.insert(new Node((unsigned char)i, freq[i]));
        }
    }
}
