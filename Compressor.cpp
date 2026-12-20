// ============================================================
// Maryam (Student 3) - Compressor
// ============================================================
#include "Compressor.h"
#include "FileManager.h"
#include "FrequencyCounter.h"
#include "HuffmanTree.h"

#include <iomanip>
#include <iostream>

using namespace std;

// Packs variable-length Huffman bit strings (e.g., "101", "00") into 8-bit bytes.
// This is where the actual space savings happen: multiple characters fit inside 1 byte!
string encodeToBytes(const string& content, string codes[256]) {
    string packedBytes = "";
    unsigned char buffer = 0;  // 8-bit bucket that collects bits one by one
    int bitCount = 0;          // How many bits are currently inside 'buffer' (0 to 8)

    // Loop through every character in the original file
    for (int i = 0; i < (int)content.length(); i++) {
        string code = codes[(unsigned char)content[i]];

        // Loop through each '0' or '1' in this character's Huffman code
        for (int j = 0; j < (int)code.length(); j++) {
            // Shift all bits in 'buffer' 1 step to the left to make space for the new bit.
            // Example: if buffer = 00000101, then (buffer << 1) becomes 00001010.
            buffer = (buffer << 1);

            // If the new bit is '1', turn on the rightmost bit using bitwise OR (| 1).
            // Example: 00001010 | 00000001 becomes 00001011.
            if (code[j] == '1') {
                buffer = buffer | 1;
            }
            bitCount++;

            // Once we have collected 8 full bits, save this byte and reset the bucket
            if (bitCount == 8) {
                packedBytes += (char)buffer;
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    // If there are leftover bits (1 to 7) at the very end, shift them left
    // to pad the remaining right-side positions with 0s so we complete the final byte.
    // (The decompressor uses originalSize from the header to ignore these padding bits.)
    if (bitCount > 0) {
        buffer = buffer << (8 - bitCount);
        packedBytes += (char)buffer;
    }

    return packedBytes;
}

// Runs the complete file compression pipeline from start to finish.
void compressFile(string inputPath, string outputPath) {
    // Prevent overwriting the input file with itself
    if (inputPath == outputPath) {
        cout << "Error: Input and output files must be different.\n";
        return;
    }

    // Step 1 (Seif - File Manager): Read all bytes of the original file
    string content;
    if (!readFileBytes(inputPath, content)) {
        return;
    }

    int originalSize = (int)content.length();
    int freq[256];

    // Step 2 (Fady - Frequency Counter): Count how often each byte appears
    countFrequencies(content, freq);

    // Edge case: if the file is empty (0 bytes), just write an empty header and finish
    if (originalSize == 0) {
        long long totalWritten = 0;
        if (writeCompressedFile(outputPath, 0, freq, "", totalWritten)) {
            cout << "Compressed empty file successfully.\n";
        }
        return;
    }

    // Insert all non-zero character frequencies into our manual Min-Heap
    MinHeap pq;
    preparePriorityQueue(freq, pq);

    // Step 3 (Marwan - Huffman Tree): Build optimal prefix tree & generate codes
    Node* root = buildHuffmanTree(pq);
    string codes[256];
    generateCodes(root, "", codes);

    // Step 4 (Maryam - Compressor): Pack Huffman codes into binary bytes
    string packedBytes = encodeToBytes(content, codes);

    // Step 5 (Seif - File Manager): Write header + packed bytes to the .huff file
    long long compressedSize = 0;
    bool ok = writeCompressedFile(outputPath, originalSize, freq, packedBytes, compressedSize);

    // Always free the Huffman Tree from memory to prevent memory leaks
    deleteTree(root);

    if (!ok) {
        return;
    }

    // Print compression statistics
    double ratio = ((double)compressedSize / originalSize) * 100.0;
    cout << "\nCompression successful!\n";
    cout << "Original size   : " << originalSize << " bytes\n";
    cout << "Compressed size : " << compressedSize << " bytes\n";
    cout << fixed << setprecision(2);
    cout << "Space saved     : " << (100.0 - ratio) << "%\n";
}
