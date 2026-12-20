#include "FileManager.h"

#include <fstream>
#include <iostream>

using namespace std;

string stripQuotes(string path) {
    if (path.length() >= 2 && path.front() == '"' && path.back() == '"') {
        return path.substr(1, path.length() - 2);
    }
    return path;
}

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

    int uniqueCount = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            uniqueCount++;
        }
    }

    outFile << "HUFF " << originalSize << " " << uniqueCount << "\n";

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            outFile << i << " " << freq[i] << "\n";
        }
    }

    for (int i = 0; i < (int)packedBytes.length(); i++) {
        outFile.put(packedBytes[i]);
    }

    totalWrittenSize = outFile.tellp();
    outFile.close();
    return true;
}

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

    string magic;
    int uniqueCount = 0;
    inFile >> magic >> originalSize >> uniqueCount;

    if (!inFile || magic != "HUFF" || originalSize < 0 || uniqueCount < 0 || uniqueCount > 256) {
        cout << "Error: Invalid or corrupted Huffman file.\n";
        inFile.close();
        return false;
    }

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

    inFile.get();

    char c;
    while (inFile.get(c)) {
        packedBytes += c;
    }

    inFile.close();
    return true;
}
