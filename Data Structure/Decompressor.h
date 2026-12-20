// ============================================================
// Salma (Student 4) - Decompressor
// Responsibility: Reconstructs the exact original file from a
//                 compressed .huff file by walking the Huffman Tree.
// ============================================================
#ifndef DECOMPRESSOR_H
#define DECOMPRESSOR_H

#include <string>
#include "FrequencyCounter.h"

// Reads 'packedBytes' bit-by-bit (0 = go left, 1 = go right) from the tree root.
// Every time a leaf is reached, appends its character to 'restoredContent'
// and returns to the root. Stops once 'originalSize' bytes are restored.
// Time Complexity: O(N), where N is the original file size.
bool decodeBytes(const std::string& packedBytes,
                 Node* root,
                 int originalSize,
                 std::string& restoredContent);

// Full decompression workflow:
// 1. Reads header & compressed bytes from .huff file (Seif)
// 2. Rebuilds MinHeap from frequency table (Fady)
// 3. Rebuilds exact same Huffman Tree (Marwan)
// 4. Decodes bits back to original characters (Salma)
// 5. Saves restored file to disk (Seif)
void decompressFile(std::string inputPath, std::string outputPath);

#endif // DECOMPRESSOR_H
