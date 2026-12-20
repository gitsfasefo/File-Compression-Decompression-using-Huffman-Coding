#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <string>

std::string encodeToBytes(const std::string& content, std::string codes[256]);

void compressFile(std::string inputPath, std::string outputPath);

#endif
