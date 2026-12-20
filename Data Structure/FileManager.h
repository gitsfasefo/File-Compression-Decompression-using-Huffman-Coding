#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>

std::string stripQuotes(std::string path);

bool readFileBytes(std::string filename, std::string& content);

bool writeFileBytes(std::string filename, const std::string& content);

bool writeCompressedFile(std::string filename,
                         int originalSize,
                         int freq[256],
                         const std::string& packedBytes,
                         long long& totalWrittenSize);

bool readCompressedFile(std::string filename,
                        int& originalSize,
                        int freq[256],
                        std::string& packedBytes);

#endif
