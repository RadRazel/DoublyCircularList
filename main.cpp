#include <iostream>
#include <limits>
#include <string>
#include "ListManager.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printMainMenu() {
    std::cout << "\n========== ГЛАВНОЕ МЕНЮ ==========\n"
              << "1. Создать новый список\n"
              << "2. Удалить список\n"
              << "3. Работа со списком\n"
              << "4. Показать все списки\n"
              << "5. Копировать список\n"
              << "6. Переместить список (move)\n"
              << "0. Выход\n"
              << "==================================\n"
              << "Выбор: ";
}

void printListMenu() {
    std::cout << "\n--- Операции со списком ---\n"
              << "1. Вставить после текущего\n"
              << "2. Вставить перед текущим\n"
              << "3. Удалить текущий элемент\n"
              << "4. Перейти к следующему (next)\n"
              << "5. Перейти к предыдущему (prev)\n"
              << "6. Показать текущий элемент\n"
              << "7. Показать весь список\n"
              << "8. Размер списка\n"
              << "0. Назад\n"
              << "------------------------------\n"
              << "Выбор: ";
}

void showAllLists(const ListManager<int>& manager) {
    if (manager.count() == 0) {
        std::cout << "Нет списков.\n";
        return;
    }
    for (std::size_t i = 0; i < manager.count(); ++i) {
        std::cout << "  [" << i << "] " << manager.getList(i) << "\n";
    }
}

void workWithList(ListManager<int>& manager) {
    std::cout << "Списков: " << manager.count() << "\n";
    if (manager.count() == 0) {
        std::cout << "Сначала создайте список.\n";
        return;
    }
    showAllLists(manager);

    std::cout << "Номер списка: ";
    std::size_t idx;
    std::cin >> idx;
    if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; return; }
    if (idx >= manager.count()) { std::cout << "Нет списка с таким номером.\n"; return; }

    DoublyCircularList<int>& list = manager.getList(idx);

    int ch = -1;
    while (ch != 0) {
        printListMenu();
        std::cin >> ch;
        if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; ch = -1; continue; }

        switch (ch) {
            case 1: {
                std::cout << "Значение: ";
                int val;
                std::cin >> val;
                if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; break; }
                list.insertAfter(val);
                std::cout << "Вставлено после текущего. Список: " << list << "\n";
                break;
            }
            case 2: {
                std::cout << "Значение: ";
                int val;
                std::cin >> val;
                if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; break; }
                list.insertBefore(val);
                std::cout << "Вставлено перед текущим. Список: " << list << "\n";
                break;
            }
            case 3: {
                try {
                    list.removeCurrent();
                    std::cout << "Текущий элемент удалён. Список: " << list << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                try {
                    list.next();
                    const int* cur = list.getCurrent();
                    if (cur)
                        std::cout << "Переход вперёд. Текущий: " << *cur << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 5: {
                try {
                    list.prev();
                    const int* cur = list.getCurrent();
                    if (cur)
                        std::cout << "Переход назад. Текущий: " << *cur << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 6: {
                const int* cur = list.getCurrent();
                if (cur)
                    std::cout << "Текущий элемент: " << *cur << "\n";
                else
                    std::cout << "Список пуст.\n";
                break;
            }
            case 7:
                std::cout << "Список [" << idx << "]: " << list << "\n";
                std::cout << "Размер: " << list.size() << "\n";
                break;
            case 8:
                std::cout << "Размер: " << list.size() << "\n";
                break;
            case 0:
                std::cout << "Возврат в главное меню.\n";
                break;
            default:
                std::cout << "Неверный пункт.\n";
        }
    }
}

int main() {
    ListManager<int> manager;

    std::cout << "=== Двусвязный кольцевой список ===\n";

    int choice = -1;
    while (choice != 0) {
        printMainMenu();
        std::cin >> choice;
        if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; choice = -1; continue; }

        switch (choice) {
            case 1:
                manager.addList();
                std::cout << "Создан новый список [" << (manager.count() - 1) << "]\n";
                break;
            case 2: {
                if (manager.count() == 0) { std::cout << "Нет списков.\n"; break; }
                showAllLists(manager);
                std::cout << "Номер списка для удаления: ";
                std::size_t idx;
                std::cin >> idx;
                if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; break; }
                try {
                    manager.removeList(idx);
                    std::cout << "Список удалён.\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 3:
                workWithList(manager);
                break;
            case 4:
                showAllLists(manager);
                break;
            case 5: {
                if (manager.count() == 0) { std::cout << "Нет списков.\n"; break; }
                showAllLists(manager);
                std::cout << "Номер списка для копирования: ";
                std::size_t idx;
                std::cin >> idx;
                if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; break; }
                if (idx >= manager.count()) { std::cout << "Неверный номер.\n"; break; }
                {
                    DoublyCircularList<int> copy = manager.getList(idx);
                    manager.addList();
                    manager.getList(manager.count() - 1) = copy;
                    std::cout << "Список [" << idx << "] скопирован в ["
                              << (manager.count() - 1) << "]\n";
                }
                break;
            }
            case 6: {
                if (manager.count() == 0) { std::cout << "Нет списков.\n"; break; }
                showAllLists(manager);
                std::cout << "Номер списка для перемещения: ";
                std::size_t idx;
                std::cin >> idx;
                if (std::cin.fail()) { clearInput(); std::cout << "Некорректный ввод\n"; break; }
                if (idx >= manager.count()) { std::cout << "Неверный номер.\n"; break; }
                {
                    DoublyCircularList<int> moved = std::move(manager.getList(idx));
                    manager.addList();
                    manager.getList(manager.count() - 1) = std::move(moved);
                    std::cout << "Список перемещён из [" << idx << "] в ["
                              << (manager.count() - 1) << "]\n";
                    std::cout << "Исходный список [" << idx << "] теперь пуст: "
                              << manager.getList(idx) << "\n";
                }
                break;
            }
            case 0:
                std::cout << "Выход из программы.\n";
                break;
            default:
                std::cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}
