#include "modes.h"
#include "file_utils.h"
#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>

using namespace std;

extern atomic<bool> g_terminate;
extern mutex g_console_mutex;

void runOnce(const Config& cfg) {
    cout << "Разовый режим. Поиск файлов по маске: " << cfg.mask << endl;
    auto files = findFilesByMask(cfg.inputDir, cfg.mask);
    if (files.empty()) {
        cout << "Файлы не найдены." << endl;
        return;
    }
    cout << "Найдено файлов: " << files.size() << endl;

    for (const auto& file : files) {
        if (g_terminate) break;
        processSingleFile(file, cfg);
    }
    cout << "Обработка завершена." << endl;
}

void runTimer(const Config& cfg) {
    cout << "Таймерный режим, интервал " << cfg.pollIntervalSec << " сек." << endl;
    while (!g_terminate) {
        auto files = findFilesByMask(cfg.inputDir, cfg.mask);
        if (!files.empty()) {
            {
                lock_guard<mutex> lock(g_console_mutex);
                cout << "\nНайдено новых файлов: " << files.size() << endl;
            }
            Config timerCfg = cfg;
            timerCfg.deleteInput = true; // в таймерном режиме всегда удаляем
            for (const auto& file : files) {
                if (g_terminate) break;
                processSingleFile(file, timerCfg);
            }
        }
        for (int i = 0; i < cfg.pollIntervalSec && !g_terminate; ++i) {
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
    cout << "Мониторинг остановлен." << endl;
}