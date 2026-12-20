#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <string>
#include "HuffmanNode.h"
#include "FrequencyCounter.h"

Node* buildHuffmanTree(MinHeap& pq);

void generateCodes(Node* root, std::string code, std::string codes[256]);

void deleteTree(Node* root);

void printCodes(int freq[256], std::string codes[256]);

#endif
