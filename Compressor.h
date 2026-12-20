// ============================================================
// Maryam (Student 3) - Compressor
// Responsibility: Encodes characters using their Huffman codes,
//                 packs bits into bytes, and creates the .huff file.
// ============================================================
#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <string>

// Replaces each byte in 'content' with its variable-length Huffman code
// and packs every 8 bits into 1 real binary byte.
// Time Complexity: O(N), where N is the file size in bytes.
std::string encodeToBytes(const std::string& content, std::string codes[256]);

// Full compression workflow:
// 1. Reads original file (Seif)
// 2. Counts frequencies & fills MinHeap (Fady)
// 3. Builds Huffman Tree & generates codes (Marwan)
// 4. Packs bits into bytes (Maryam)
// 5. Saves header + compressed bytes to .huff file (Seif)
void compressFile(std::string inputPath, std::string outputPath);

#endif // COMPRESSOR_H
