#include "Menu.h"
#include <iostream>
#include <limits>
#include "FileIO.h"

Menu::Menu(SubscriptionManager& manager, const std::string& filename) 
    : manager(manager), filename(filename) {}

void Menu::clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Subscription Menu::promptForSubscription(bool isEdit, std::string existingId) {
    Subscription sub;
    std::cout << "Введите ID: ";
    std::getline(std::cin, sub.id);
    if (isEdit && sub.id.empty()) sub.id = existingId;

    std::cout << "Название сервиса: ";
    std::getline(std::cin, sub.service_name);
    
    std::cout << "Категория (Развлечения, Софт, Обучение, Коммунальные, Другое): ";
    std::getline(std::cin, sub.category);
    
    std::cout << "Ежемесячная стоимость: ";
    while (!(std::cin >> sub.monthly_cost) || sub.monthly_cost <= 0) {
        std::cout << "Некорректная стоимость. Введите число > 0: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    std::cout << "Цикл оплаты (Ежемесячно/Ежегодно): ";
    std::getline(std::cin, sub.billing_cycle);
    
    std::cout << "Дата следующего платежа (YYYY-MM-DD): ";
    std::getline(std::cin, sub.next_payment_date);
    
    std::cout << "Статус (Активна/Отменена): ";
    std::getline(std::cin, sub.status);
    
    return sub;
}

void Menu::printSubscriptions(const std::vector<Subscription>& subs) const {
    if (subs.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }
    std::cout << "--------------------------------------------------------------------------------\n";
    std::cout << "ID | Название | Категория | Стоимость | Цикл | Дата платежа | Статус\n";
    std::cout << "--------------------------------------------------------------------------------\n";
    for (const auto& s : subs) {
        std::cout << s.id << " | " << s.service_name << " | " << s.category 
                  << " | " << s.monthly_cost << " | " << s.billing_cycle 
                  << " | " << s.next_payment_date << " | " << s.status << "\n";
    }
    std::cout << "--------------------------------------------------------------------------------\n";
}

void Menu::run() {
    int choice = 0;
    do {
        std::cout << "\n=== Управление подписками ===\n";
        std::cout << "1. Добавить подписку\n";
        std::cout << "2. Редактировать подписку\n";
        std::cout << "3. Удалить подписку\n";
        std::cout << "4. Показать все подписки\n";
        std::cout << "5. Поиск по названию\n";
        std::cout << "6. Фильтр по категории\n";
        std::cout << "7. Фильтр по стоимости\n";
        std::cout << "8. Сортировка (по стоимости, дате, имени)\n";
        std::cout << "9. Аналитика (Расходы, ближайшие платежи, топ категорий)\n";
        std::cout << "10. Сохранить в файл\n";
        std::cout << "0. Выход (с автосохранением)\n";
        std::cout << "Выберите действие: ";
        
        if (!(std::cin >> choice)) {
            clearInputBuffer();
            std::cout << "Некорректный ввод.\n";
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: {
                Subscription sub = promptForSubscription();
                if (sub.isValid() && manager.getAll().empty() == false ? true : true) {
                    manager.add(sub);
                    std::cout << "Подписка добавлена.\n";
                } else {
                    std::cout << "Ошибка валидации или неуникальный ID.\n";
                }
                break;
            }
            case 2: {
                std::cout << "Введите ID для редактирования: ";
                std::string id; std::getline(std::cin, id);
                Subscription new_sub = promptForSubscription(true, id);
                if (manager.edit(id, new_sub)) std::cout << "Успешно обновлено.\n";
                else std::cout << "Ошибка обновления.\n";
                break;
            }
            case 3: {
                std::cout << "Введите ID или название для удаления: ";
                std::string val; std::getline(std::cin, val);
                if (manager.remove(val)) std::cout << "Удалено.\n";
                else std::cout << "Не найдено.\n";
                break;
            }
            case 4:
                printSubscriptions(manager.getAll());
                break;
            case 5: {
                std::cout << "Введите название для поиска: ";
                std::string name; std::getline(std::cin, name);
                printSubscriptions(manager.searchByName(name));
                break;
            }
            case 6: {
                std::cout << "Введите категорию: ";
                std::string cat; std::getline(std::cin, cat);
                printSubscriptions(manager.filterByCategory(cat));
                break;
            }
            case 7: {
                double min, max;
                std::cout << "Минимальная стоимость: "; std::cin >> min;
                std::cout << "Максимальная стоимость: "; std::cin >> max;
                clearInputBuffer();
                printSubscriptions(manager.filterByCost(min, max));
                break;
            }
            case 8: {
                std::cout << "1-По стоимости (возр), 2-По стоимости (убыв), 3-По дате, 4-По имени: ";
                int sortChoice; std::cin >> sortChoice; clearInputBuffer();
                if (sortChoice == 1) manager.sortByCost(true);
                else if (sortChoice == 2) manager.sortByCost(false);
                else if (sortChoice == 3) manager.sortByDate();
                else if (sortChoice == 4) manager.sortByName();
                std::cout << "Отсортировано. Используйте п.4 для просмотра.\n";
                break;
            }
            case 9: {
                std::cout << "\n--- Аналитика ---\n";
                std::cout << "Суммарные ежемесячные расходы: " << manager.getTotalMonthlyCost() << " руб.\n";
                std::cout << "Платежи в ближайшие 7 дней:\n";
                printSubscriptions(manager.getDueIn7Days());
                std::cout << "Топ-3 категории по стоимости:\n";
                auto top3 = manager.getTop3Categories();
                for (size_t i = 0; i < top3.size(); ++i) {
                    std::cout << (i+1) << ". " << top3[i].first << ": " << top3[i].second << " руб.\n";
                }
                break;
            }
            case 10:
                if (FileIO::save(filename, manager.getAll())) std::cout << "Сохранено.\n";
                else std::cout << "Ошибка сохранения.\n";
                break;
            case 0:
                FileIO::save(filename, manager.getAll());
                std::cout << "Данные сохранены. Выход.\n";
                break;
            default:
                std::cout << "Неверный выбор.\n";
        }
    } while (choice != 0);
}