// ============================================================
// Seif (Student 5) - File Manager
// ============================================================
#include "FileManager.h"

#include <fstream>
#include <iostream>

using namespace std;

// Strips leading and trailing double quotes (useful when pasting Windows paths).
string stripQuotes(string path) {
    if (path.length() >= 2 && path.front() == '"' && path.back() == '"') {
        return path.substr(1, path.length() - 2);
    }
    return path;
}

// Opens a file in binary mode (ios::binary) so every byte (including spaces,
// newlines, and non-ASCII bytes) is read accurately without modification.
bool readFileBytes(string filename, string& content) {
    content = "";

    ifstream inFile(filename, ios::binary);
    if (!inFile) {
        cout << "Error: Could not open file \"" << filename << "\".\n";
        return false;
    }

    char c;
    while (inFile.get(c)) {
        content += c;
    }

    inFile.close();
    return true;
}

// Writes all bytes of 'content' to 'filename' in binary mode.
bool writeFileBytes(string filename, const string& content) {
    ofstream outFile(filename, ios::binary);
    if (!outFile) {
        cout << "Error: Could not create output file \"" << filename << "\".\n";
        return false;
    }

    for (int i = 0; i < (int)content.length(); i++) {
        outFile.put(content[i]);
    }

    outFile.close();
    return true;
}

// Writes the complete .huff file (header + packed binary data).
// The header stores the frequency table so the decompressor can rebuild
// the exact same Huffman Tree later without needing any extra files.
bool writeCompressedFile(string filename,
                         int originalSize,
                         int freq[256],
                         const string& packedBytes,
                         long long& totalWrittenSize) {
    totalWrittenSize = 0;

    ofstream outFile(filename, ios::binary);
    if (!outFile) {
        cout << "Error: Could not create output file \"" << filename << "\".\n";
        return false;
    }

    // Count how many unique byte values appear in the file
    int uniqueCount = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            uniqueCount++;
        }
    }

    // Write header: magic signature "HUFF", original file size, and unique byte count
    outFile << "HUFF " << originalSize << " " << uniqueCount << "\n";

    // Write one line per unique character: "<ASCII value> <frequency>"
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            outFile << i << " " << freq[i] << "\n";
        }
    }

    // Write the packed compressed binary bytes right after the header
    for (int i = 0; i < (int)packedBytes.length(); i++) {
        outFile.put(packedBytes[i]);
    }

    // tellp() returns the total number of bytes written (header + compressed data)
    totalWrittenSize = outFile.tellp();
    outFile.close();
    return true;
}

// Reads a .huff file, validates its format, and extracts its frequency table & packed bytes.
bool readCompressedFile(string filename,
                        int& originalSize,
                        int freq[256],
                        string& packedBytes) {
    originalSize = 0;
    packedBytes = "";
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    ifstream inFile(filename, ios::binary);
    if (!inFile) {
        cout << "Error: Could not open file \"" << filename << "\".\n";
        return false;
    }

    // Step 1: Read and check the magic signature ("HUFF") and metadata
    string magic;
    int uniqueCount = 0;
    inFile >> magic >> originalSize >> uniqueCount;

    if (!inFile || magic != "HUFF" || originalSize < 0 || uniqueCount < 0 || uniqueCount > 256) {
        cout << "Error: Invalid or corrupted Huffman file.\n";
        inFile.close();
        return false;
    }

    // Step 2: Read the frequency table entries and verify their total matches originalSize
    int sumFreq = 0;
    for (int i = 0; i < uniqueCount; i++) {
        int byteVal, count;
        inFile >> byteVal >> count;
        if (!inFile || byteVal < 0 || byteVal > 255 || count <= 0) {
            cout << "Error: Corrupted frequency table in file.\n";
            inFile.close();
            return false;
        }
        freq[byteVal] = count;
        sumFreq += count;
    }

    if (sumFreq != originalSize) {
        cout << "Error: Header sizes do not match.\n";
        inFile.close();
        return false;
    }

    // Consume the single '\n' character right after the last frequency line,
    // so the next byte read is the very first byte of compressed binary data.
    inFile.get();

    // Step 3: Read all remaining packed binary bytes until end of file
    char c;
    while (inFile.get(c)) {
        packedBytes += c;
    }

    inFile.close();
    return true;
}
