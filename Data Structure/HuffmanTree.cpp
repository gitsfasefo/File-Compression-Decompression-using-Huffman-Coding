// ============================================================
// Marwan (Student 1) - Huffman Tree
// ============================================================
#include "HuffmanTree.h"

#include <iostream>

using namespace std;

// Builds the Huffman Tree using Huffman's greedy algorithm:
// Always combine the two nodes with the smallest frequencies first,
// so rare characters end up deeper (longer codes) and frequent
// characters stay near the root (shorter codes).
Node* buildHuffmanTree(MinHeap& pq) {
    // If the priority queue is empty (empty file), there is no tree to build.
    if (pq.isEmpty()) {
        return nullptr;
    }

    // Keep merging the two smallest nodes until only 1 root node is left.
    while (pq.getSize() > 1) {
        Node* left = pq.extractMin();   // Smallest frequency node -> becomes left child ('0')
        Node* right = pq.extractMin();  // Second smallest node    -> becomes right child ('1')

        // Create an internal parent node with their combined frequency.
        Node* parent = new Node(0, left->freq + right->freq, left, right);

        // Put the new combined node back into the Min-Heap.
        pq.insert(parent);
    }

    // The single remaining node in the heap is the root of the Huffman Tree.
    return pq.extractMin();
}

// Walks the tree recursively to build each character's prefix-free binary code.
// Prefix-free means no character's code is the beginning of another character's code.
void generateCodes(Node* root, string code, string codes[256]) {
    if (root == nullptr) {
        return;
    }

    // Base case: we reached a leaf node -> save the accumulated binary code.
    if (root->isLeaf()) {
        // Edge case: if the file contains only 1 unique character (e.g., "AAAA"),
        // the root itself is a leaf, so 'code' is empty. Give it the 1-bit code "0".
        if (code == "") {
            codes[root->ch] = "0";
        } else {
            codes[root->ch] = code;
        }
        return;
    }

    // Recursive step: left edge adds '0', right edge adds '1'.
    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

// Post-order traversal to safely delete every node from memory.
void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);   // Delete left subtree first
    deleteTree(root->right);  // Delete right subtree second
    delete root;              // Delete current node last
}

// Displays a readable table of every character, its frequency, and its Huffman code.
void printCodes(int freq[256], string codes[256]) {
    cout << "\nChar\t\tFreq\tCode\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            // Print friendly labels for whitespace and non-printable characters
            if (i == ' ')                 cout << "[SPACE]\t\t";
            else if (i == '\n')           cout << "[\\n]\t\t";
            else if (i == '\r')           cout << "[\\r]\t\t";
            else if (i == '\t')           cout << "[\\t]\t\t";
            else if (i >= 33 && i <= 126) cout << "'" << (char)i << "'\t\t";
            else                          cout << "ASCII(" << i << ")\t";

            cout << freq[i] << "\t" << codes[i] << "\n";
        }
    }
}
