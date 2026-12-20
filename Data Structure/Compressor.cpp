#include "Compressor.h"
#include "FileManager.h"
#include "FrequencyCounter.h"
#include "HuffmanTree.h"

#include <iomanip>
#include <iostream>

using namespace std;

string encodeToBytes(const string& content, string codes[256]) {
    string packedBytes = "";
    unsigned char buffer = 0;
    int bitCount = 0;

    for (int i = 0; i < (int)content.length(); i++) {
        string code = codes[(unsigned char)content[i]];

        for (int j = 0; j < (int)code.length(); j++) {
            buffer = (buffer << 1);

            if (code[j] == '1') {
                buffer = buffer | 1;
            }
            bitCount++;

            if (bitCount == 8) {
                packedBytes += (char)buffer;
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if (bitCount > 0) {
        buffer = buffer << (8 - bitCount);
        packedBytes += (char)buffer;
    }

    return packedBytes;
}

void compressFile(string inputPath, string outputPath) {
    if (inputPath == outputPath) {
        cout << "Error: Input and output files must be different.\n";
        return;
    }

    string content;
    if (!readFileBytes(inputPath, content)) {
        return;
    }

    int originalSize = (int)content.length();
    int freq[256];

    countFrequencies(content, freq);

    if (originalSize == 0) {
        long long totalWritten = 0;
        if (writeCompressedFile(outputPath, 0, freq, "", totalWritten)) {
            cout << "Compressed empty file successfully.\n";
        }
        return;
    }

    MinHeap pq;
    preparePriorityQueue(freq, pq);

    Node* root = buildHuffmanTree(pq);
    string codes[256];
    generateCodes(root, "", codes);

    string packedBytes = encodeToBytes(content, codes);

    long long compressedSize = 0;
    bool ok = writeCompressedFile(outputPath, originalSize, freq, packedBytes, compressedSize);

    deleteTree(root);

    if (!ok) {
        return;
    }

    double ratio = ((double)compressedSize / originalSize) * 100.0;
    cout << "\nCompression successful!\n";
    cout << "Original size   : " << originalSize << " bytes\n";
    cout << "Compressed size : " << compressedSize << " bytes\n";
    cout << fixed << setprecision(2);
    cout << "Space saved     : " << (100.0 - ratio) << "%\n";
}
