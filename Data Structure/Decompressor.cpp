// ============================================================
// Salma (Student 4) - Decompressor
// ============================================================
#include "Decompressor.h"
#include "FileManager.h"
#include "HuffmanTree.h"

#include <iostream>

using namespace std;

// Decodes the packed binary bitstream back into the original bytes using the Huffman Tree.
bool decodeBytes(const string& packedBytes,
                 Node* root,
                 int originalSize,
                 string& restoredContent) {
    restoredContent = "";

    // Empty file edge case
    if (originalSize == 0) {
        return true;
    }
    if (root == nullptr) {
        return false;
    }

    // Special case: if the file contained only 1 unique character (e.g., "AAAA"),
    // the root itself is a leaf, so simply repeat that character originalSize times.
    if (root->isLeaf()) {
        for (int i = 0; i < originalSize; i++) {
            restoredContent += (char)root->ch;
        }
        return true;
    }

    Node* current = root; // Start walking from the root of the Huffman Tree
    int decoded = 0;      // Number of original bytes restored so far

    // Process each compressed byte one by one
    for (int i = 0; i < (int)packedBytes.length() && decoded < originalSize; i++) {
        unsigned char byte = (unsigned char)packedBytes[i];

        // Extract each of the 8 bits from left (bit 7, MSB) to right (bit 0, LSB).
        // Stop immediately once decoded == originalSize (this ignores trailing padding bits).
        for (int bitIndex = 7; bitIndex >= 0 && decoded < originalSize; bitIndex--) {
            // Move the bit at 'bitIndex' all the way to the right, then keep only that 1 bit.
            // Example: byte = 10110000, bitIndex = 7 -> (byte >> 7) = 00000001 -> (& 1) = 1.
            int bit = (byte >> bitIndex) & 1;

            // Follow the Huffman Tree: 0 goes left, 1 goes right
            if (bit == 0) {
                current = current->left;
            } else {
                current = current->right;
            }

            if (current == nullptr) {
                return false;
            }

            // Reached a leaf -> we found a complete character!
            if (current->isLeaf()) {
                restoredContent += (char)current->ch;
                decoded++;
                current = root; // Reset back to root for the next character
            }
        }
    }

    // Return true only if we successfully restored all expected bytes
    return decoded == originalSize;
}

// Runs the complete file decompression pipeline from start to finish.
void decompressFile(string inputPath, string outputPath) {
    // Prevent overwriting the compressed file with itself
    if (inputPath == outputPath) {
        cout << "Error: Input and output files must be different.\n";
        return;
    }

    // Step 1 (Seif - File Manager): Read header, frequency table, and packed bytes
    int originalSize = 0;
    int freq[256];
    string packedBytes;

    if (!readCompressedFile(inputPath, originalSize, freq, packedBytes)) {
        return;
    }

    // Edge case: empty file (0 bytes)
    if (originalSize == 0) {
        if (writeFileBytes(outputPath, "")) {
            cout << "Decompressed empty file successfully.\n";
        }
        return;
    }

    // Step 2 (Fady - Frequency Counter): Rebuild Priority Queue from saved frequencies
    MinHeap pq;
    preparePriorityQueue(freq, pq);

    // Step 3 (Marwan - Huffman Tree): Rebuild the exact same Huffman Tree
    Node* root = buildHuffmanTree(pq);

    // Step 4 (Salma - Decompressor): Walk the tree bit-by-bit to decode original data
    string restoredContent;
    bool ok = decodeBytes(packedBytes, root, originalSize, restoredContent);

    // Always free the Huffman Tree from memory
    deleteTree(root);

    if (!ok) {
        cout << "Error: File ended unexpectedly or is corrupted during decompression.\n";
        return;
    }

    // Step 5 (Seif - File Manager): Write restored original bytes to disk
    if (writeFileBytes(outputPath, restoredContent)) {
        cout << "\nDecompression successful!\n";
        cout << "Restored size: " << restoredContent.length() << " bytes\n";
    }
}
