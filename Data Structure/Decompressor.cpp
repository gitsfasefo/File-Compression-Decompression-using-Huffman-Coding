#include "Decompressor.h"
#include "FileManager.h"
#include "HuffmanTree.h"

#include <iostream>

using namespace std;

bool decodeBytes(const string& packedBytes,
                 Node* root,
                 int originalSize,
                 string& restoredContent) {
    restoredContent = "";

    if (originalSize == 0) {
        return true;
    }
    if (root == nullptr) {
        return false;
    }

    if (root->isLeaf()) {
        for (int i = 0; i < originalSize; i++) {
            restoredContent += (char)root->ch;
        }
        return true;
    }

    Node* current = root;
    int decoded = 0;

    for (int i = 0; i < (int)packedBytes.length() && decoded < originalSize; i++) {
        unsigned char byte = (unsigned char)packedBytes[i];

        for (int bitIndex = 7; bitIndex >= 0 && decoded < originalSize; bitIndex--) {
            int bit = (byte >> bitIndex) & 1;

            if (bit == 0) {
                current = current->left;
            } else {
                current = current->right;
            }

            if (current == nullptr) {
                return false;
            }

            if (current->isLeaf()) {
                restoredContent += (char)current->ch;
                decoded++;
                current = root;
            }
        }
    }

    return decoded == originalSize;
}

void decompressFile(string inputPath, string outputPath) {
    if (inputPath == outputPath) {
        cout << "Error: Input and output files must be different.\n";
        return;
    }

    int originalSize = 0;
    int freq[256];
    string packedBytes;

    if (!readCompressedFile(inputPath, originalSize, freq, packedBytes)) {
        return;
    }

    if (originalSize == 0) {
        if (writeFileBytes(outputPath, "")) {
            cout << "Decompressed empty file successfully.\n";
        }
        return;
    }

    MinHeap pq;
    preparePriorityQueue(freq, pq);

    Node* root = buildHuffmanTree(pq);

    string restoredContent;
    bool ok = decodeBytes(packedBytes, root, originalSize, restoredContent);

    deleteTree(root);

    if (!ok) {
        cout << "Error: File ended unexpectedly or is corrupted during decompression.\n";
        return;
    }

    if (writeFileBytes(outputPath, restoredContent)) {
        cout << "\nDecompression successful!\n";
        cout << "Restored size: " << restoredContent.length() << " bytes\n";
    }
}
