#include <iostream>
#include <filesystem>
#include <atomic>
#include <mutex>
#include <csignal>
#include <thread>
#include "config.h"
#include "modes.h"
#include <cstdlib>

using namespace std;
namespace fs = filesystem;

atomic<bool> g_terminate{false};
mutex g_console_mutex;

void signalHandler(int) {
    g_terminate = true;
}

int main() {
    system("chcp 65001 > nul");
    signal(SIGINT, signalHandler);

    Config cfg = readConfig();

    if (!fs::exists(cfg.outputDir))
        fs::create_directories(cfg.outputDir);

    if (cfg.timerMode) {
        thread monitor(runTimer, cfg);
        cout << "\nМониторинг запущен. Нажмите Enter для выхода..." << endl;
        cin.get();
        g_terminate = true;
        monitor.join();
    } else {
        thread worker(runOnce, cfg);
        worker.join();
    }

    cout << "Программа завершена." << endl;
    return 0;
}