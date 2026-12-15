#include <iostream>
#include <limits>
#include <windows.h>
#include "Sign.h"
#include "Container.h"
#include "TextProcessor.h"
#include "Exception.h"

int readInt() {
    int val;
    if (!(std::cin >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw AppException("Ошибка ввода: ожидалось целое число.");
    }
    return val;
}

void runPart1(SignContainer& db) {
    while (true) {
        std::cout << "\nМеню: Часть 1 (Работа со списком SIGN) \n";
        std::cout << "1. Добавить запись на любую позицию (с автосортировкой по знаку зодиака)\n";
        std::cout << "2. Показать все записи\n";
        std::cout << "3. Редактировать запись\n";
        std::cout << "4. Удалить запись\n";
        std::cout << "5. Найти людей, родившихся в заданном месяце\n";
        std::cout << "6. Упорядочить записи по знакам зодиака вручную\n";
        std::cout << "0. Вернуться в главное меню\n";
        std::cout << "Выберите пункт: ";

        try {
            int choice = readInt();
            if (choice == 0) break;

            switch (choice) {
                case 1: {
                    std::cout << "Доступные позиции для вставки: от 1 до " << db.getSize() + 1 << "\n";
                    std::cout << "Введите позицию: ";
                    int pos = readInt();
                    SIGN temp;
                    std::cin >> temp;
                    db.insertAt(pos - 1, temp);
                    db.sortByZodiac();
                    std::cout << "Запись добавлена и список отсортирован по знаку зодиака.\n";
                    break;
                }
                case 2:
                    db.printAll();
                    break;
                case 3: {
                    db.printAll();
                    if (db.getSize() == 0) break;
                    std::cout << "Введите номер записи для редактирования: ";
                    int idx = readInt();
                    db.editAt(idx - 1);
                    db.sortByZodiac();
                    std::cout << "Запись обновлена.\n";
                    break;
                }
                case 4: {
                    db.printAll();
                    if (db.getSize() == 0) break;
                    std::cout << "Введите номер записи для удаления: ";
                    int idx = readInt();
                    db.removeAt(idx - 1);
                    std::cout << "Запись удалена.\n";
                    break;
                }
                case 5: {
                    std::cout << "Введите номер месяца (1-12): ";
                    int m = readInt();
                    db.findByMonth(m);
                    break;
                }
                case 6:
                    db.sortByZodiac();
                    std::cout << "Список отсортирован по знакам зодиака.\n";
                    break;
                default:
                    std::cout << "Неизвестный пункт меню.\n";
            }
        } catch (const AppException& ex) {
            std::cout << ex.what() << "\n";
        }
    }
}

void runPart2() {
    TextProcessor processor;
    while (true) {
        std::cout << "\n Меню: Часть 2 (Файловые и строковые потоки) \n";
        std::cout << "1. Ввести имя файла, искомое слово и выполнить обработку\n";
        std::cout << "0. Вернуться в главное меню\n";
        std::cout << "Выберите пункт: ";

        try {
            int choice = readInt();
            if (choice == 0) break;

            if (choice == 1) {
                std::string fname, word;
                std::cout << "Введите имя текстового файла (например, text.txt): ";
                std::getline(std::cin >> std::ws, fname);
                std::cout << "Введите слово для поиска: ";
                std::getline(std::cin >> std::ws, word);

                processor.setFileName(fname);
                processor.setTargetWord(word);
                processor.processFile();
            } else {
                std::cout << "Неизвестный пункт меню.\n";
            }
        } catch (const AppException& ex) {
            std::cout << ex.what() << "\n";
        }
    }
}

int main() {
    // настройка кодировки UTF-8 для консоли Windows
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    SignContainer database;

    while (true) {
        std::cout << "\n Главное меню \n";
        std::cout << "1. Задание 1: Стандартные потоки (класс SIGN)\n";
        std::cout << "2. Задание 2: Файловые и строковые потоки (подсчет слова в предложениях)\n";
        std::cout << "0. Выход\n";
        std::cout << "Ваш выбор: ";

        try {
            int mainChoice = readInt();
            if (mainChoice == 0) {
                std::cout << "Завершение работы программы.\n";
                break;
            } else if (mainChoice == 1) {
                runPart1(database);
            } else if (mainChoice == 2) {
                runPart2();
            } else {
                std::cout << "Неизвестный пункт меню.\n";
            }
        } catch (const AppException& ex) {
            std::cout << ex.what() << "\n";
        }
    }

    return 0;
}
