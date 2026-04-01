#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <array>
#include <cstdint>

using namespace std;

struct Config {
    string inputDir = ".";
    string mask;
    bool deleteInput = false;
    string outputDir = ".";
    bool overwrite = true;
    bool timerMode = false;
    int pollIntervalSec = 5;
    array<uint8_t, 8> xorKey{};
};

Config readConfig();

#endif // CONFIG_H