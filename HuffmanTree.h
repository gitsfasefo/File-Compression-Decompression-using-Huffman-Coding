// ============================================================
// Marwan (Student 1) - Huffman Tree
// Responsibility: Builds the optimal Huffman Binary Tree from
//                 the Min-Heap and generates binary prefix codes.
// ============================================================
#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <string>
#include "HuffmanNode.h"
#include "FrequencyCounter.h"

// Repeatedly merges the two lowest-frequency nodes from the MinHeap
// until only 1 node (the root of the Huffman Tree) remains.
// Time Complexity: O(K log K), where K <= 256 unique characters.
Node* buildHuffmanTree(MinHeap& pq);

// Recursively traverses the Huffman Tree (DFS) to assign a binary code
// to every leaf character: going left appends '0', going right appends '1'.
// Time Complexity: O(K).
void generateCodes(Node* root, std::string code, std::string codes[256]);

// Frees all dynamically allocated tree nodes using post-order traversal
// (deletes children before deleting the parent) to avoid memory leaks.
// Time Complexity: O(K).
void deleteTree(Node* root);

// Prints the character frequency table along with each character's Huffman code.
void printCodes(int freq[256], std::string codes[256]);

#endif // HUFFMAN_TREE_H
