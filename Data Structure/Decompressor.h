#ifndef DECOMPRESSOR_H
#define DECOMPRESSOR_H

#include <string>
#include "FrequencyCounter.h"

bool decodeBytes(const std::string& packedBytes,
                 Node* root,
                 int originalSize,
                 std::string& restoredContent);

void decompressFile(std::string inputPath, std::string outputPath);

#endif
