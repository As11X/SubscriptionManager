#include <iostream>
#include "SubscriptionManager.h"
#include "FileIO.h"
#include "Menu.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    // Корректное отображение кириллицы в Windows
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    #endif

    const std::string filename = "data/subscriptions.txt";
    SubscriptionManager manager;

    if (FileIO::load(filename, const_cast<std::vector<Subscription>&>(manager.getAll()))) {
        std::cout << "Данные успешно загружены из " << filename << "\n";
    } else {
        std::cout << "Файл не найден или пуст. Начинаем с чистого листа.\n";
    }

    Menu menu(manager, filename);
    menu.run();

    return 0;
}