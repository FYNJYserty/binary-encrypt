#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <filesystem>
#include <vector>
#include <functional>
#include "config.h"

using namespace std;

namespace fs = filesystem;

vector<fs::path> findFilesByMask(const fs::path& dir, const string& mask);
fs::path generateOutputFileName(const fs::path& inputPath, const fs::path& outputDir, bool overwrite);
bool applyXorToFile(const fs::path& inputPath, const fs::path& outputPath,
                    const array<uint8_t, 8>& key,
                    function<void(double)> progressCallback);
bool processSingleFile(const fs::path& inputPath, const Config& cfg);

#endif // FILE_UTILS_H