// ============================================================
// Seif (Student 5) - File Manager
// Responsibility: Handles all file reading and writing in binary mode
//                 (original files, compressed .huff files, and restored files).
// ============================================================
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>

// Removes surrounding quotes ("...") if the user pasted a path via Windows "Copy as path".
std::string stripQuotes(std::string path);

// Reads all bytes of any file (text or binary) into 'content'.
// Returns false if the file cannot be opened.
bool readFileBytes(std::string filename, std::string& content);

// Writes all bytes of 'content' to a file in binary mode.
// Returns false if the file cannot be created.
bool writeFileBytes(std::string filename, const std::string& content);

// Saves a .huff file with:
//   Line 1: "HUFF <originalSize> <uniqueCount>"
//   Next lines: "<byteValue> <frequency>" for each unique byte
//   Remaining bytes: the packed binary compressed data
bool writeCompressedFile(std::string filename,
                         int originalSize,
                         int freq[256],
                         const std::string& packedBytes,
                         long long& totalWrittenSize);

// Reads and validates a .huff file: checks the "HUFF" signature,
// loads the frequency table, and extracts the packed binary bytes.
bool readCompressedFile(std::string filename,
                        int& originalSize,
                        int freq[256],
                        std::string& packedBytes);

#endif // FILE_MANAGER_H
