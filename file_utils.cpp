#include "file_utils.h"
#include <iostream>
#include <fstream>
#include <regex>
#include <mutex>
#include <iomanip>
#include <atomic>

using namespace std;
extern atomic<bool> g_terminate;
extern mutex g_console_mutex;

static bool matchMask(const string& filename, const string& mask) {
    string regexMask;
    for (char c : mask) {
        if (c == '*') regexMask += ".*";
        else if (c == '?') regexMask += ".";
        else regexMask += c;
    }
    regex pattern(regexMask, regex::icase);
    return regex_match(filename, pattern);
}

vector<fs::path> findFilesByMask(const fs::path& dir, const string& mask) {
    vector<fs::path> result;
    if (!fs::exists(dir) || !fs::is_directory(dir))
        return result;

    for (const auto& entry : fs::directory_iterator(dir)) {
        if (fs::is_regular_file(entry)) {
            string fname = entry.path().filename().string();
            if (matchMask(fname, mask))
                result.push_back(entry.path());
        }
    }
    return result;
}

fs::path generateOutputFileName(const fs::path& inputPath, const fs::path& outputDir, bool overwrite) {
    string baseName = inputPath.stem().string();
    string ext = inputPath.extension().string();
    fs::path outPath = outputDir / (baseName + ext);

    if (overwrite) {
        return outPath;
    } else {
        int counter = 1;
        while (fs::exists(outPath)) {
            string newName = baseName + "_" + to_string(counter) + ext;
            outPath = outputDir / newName;
            ++counter;
        }
        return outPath;
    }
}

bool applyXorToFile(const fs::path& inputPath, const fs::path& outputPath,
                    const array<uint8_t, 8>& key,
                    function<void(double)> progressCallback) {
    const size_t bufferSize = 64 * 1024;
    ifstream inFile(inputPath, ios::binary);
    if (!inFile) {
        lock_guard<mutex> lock(g_console_mutex);
        cerr << "Не удалось открыть входной файл: " << inputPath << endl;
        return false;
    }

    ofstream outFile(outputPath, ios::binary);
    if (!outFile) {
        lock_guard<mutex> lock(g_console_mutex);
        cerr << "Не удалось создать выходной файл: " << outputPath << endl;
        return false;
    }

    inFile.seekg(0, ios::end);
    streamsize totalSize = inFile.tellg();
    inFile.seekg(0, ios::beg);

    if (totalSize <= 0) return true;

    vector<char> buffer(bufferSize);
    streamsize processedBytes = 0;
    size_t keyIndex = 0;

    while (inFile.read(buffer.data(), bufferSize) || inFile.gcount() > 0) {
        streamsize bytesRead = inFile.gcount();
        for (streamsize i = 0; i < bytesRead; ++i) {
            buffer[i] ^= key[keyIndex];
            keyIndex = (keyIndex + 1) % key.size();
        }
        outFile.write(buffer.data(), bytesRead);
        processedBytes += bytesRead;
        if (totalSize > 0 && progressCallback) {
            progressCallback(100.0 * processedBytes / totalSize);
        }
        if (g_terminate) {
            lock_guard<mutex> lock(g_console_mutex);
            cout << "\nОбработка прервана пользователем." << endl;
            return false;
        }
    }
    return true;
}

bool processSingleFile(const fs::path& inputPath, const Config& cfg) {
    fs::path outputPath = generateOutputFileName(inputPath, cfg.outputDir, cfg.overwrite);

    if (!fs::exists(cfg.outputDir))
        fs::create_directories(cfg.outputDir);

    {
        lock_guard<mutex> lock(g_console_mutex);
        cout << "Обработка: " << inputPath.filename().string() << " -> "
                  << outputPath.filename().string() << endl;
    }

    bool success = false;
    try {
        auto progressCallback = [&](double percent) {
            lock_guard<mutex> lock(g_console_mutex);
            cout << "\rПрогресс: " << fixed << setprecision(1) << percent << "%   ";
            cout.flush();
        };

        success = applyXorToFile(inputPath, outputPath, cfg.xorKey, progressCallback);
        if (success) {
            lock_guard<mutex> lock(g_console_mutex);
            cout << "\rПрогресс: 100.0%   " << endl;
        }
    } catch (const exception& e) {
        lock_guard<mutex> lock(g_console_mutex);
        cerr << "Ошибка при обработке " << inputPath << ": " << e.what() << endl;
        success = false;
    }

    if (success && cfg.deleteInput) {
        try {
            fs::remove(inputPath);
        } catch (const exception& e) {
            lock_guard<mutex> lock(g_console_mutex);
            cerr << "Не удалось удалить исходный файл: " << inputPath << endl;
        }
    }

    return success;
}