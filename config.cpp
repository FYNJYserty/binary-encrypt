#include "config.h"
#include <iostream>
#include <string>

using namespace std;

static string inputString(const string& prompt, const string& def = "") {
    cout << prompt;
    string line;
    getline(cin, line);
    return line.empty() ? def : line;
}

Config readConfig() {
    Config cfg;

    cfg.inputDir = inputString("Входная директория (пусто = текущая): ", ".");
    cfg.mask = inputString("Маска входных файлов (например, *.txt): ");
    string delChoice = inputString("Удалять входные файлы после обработки? (y/n): ", "n");
    cfg.deleteInput = (delChoice == "y" || delChoice == "Y");

    cfg.outputDir = inputString("Путь для сохранения результатов (пусто = текущая папка): ", ".");
    string conflictChoice = inputString("При конфликте имён: перезапись (o) или добавление счётчика (c)?: ", "o");
    cfg.overwrite = (conflictChoice == "o" || conflictChoice == "O");

    string modeChoice = inputString("Режим работы: разовый (o) или по таймеру (t)?: ", "o");
    cfg.timerMode = (modeChoice == "t" || modeChoice == "T");

    if (cfg.timerMode) {
        string intervalStr = inputString("Интервал опроса (сек): ", "5");
        cfg.pollIntervalSec = stoi(intervalStr);
    }

    cout << "Введите 8-байтовый ключ (8 символов, например, ABCDEFGH): ";
    string keyStr;
    getline(cin, keyStr);
    if (keyStr.length() >= 8) {
        for (size_t i = 0; i < 8; ++i)
            cfg.xorKey[i] = static_cast<uint8_t>(keyStr[i]);
    } else {
        cerr << "Введено меньше 8 символов, ключ будет заполнен нулями." << endl;
    }

    return cfg;
}