#include "Container.h"
#include "Exception.h"
#include <iostream>
#include <limits>

SignContainer::SignContainer() : items(nullptr), size(0) {
    std::cout << "[Лог] Вызван конструктор по умолчанию для SignContainer\n";
}

SignContainer::SignContainer(const SignContainer& other) : items(nullptr), size(other.size) {
    if (size > 0) {
        items = new SIGN*[size];
        for (int i = 0; i < size; ++i) {
            items[i] = new SIGN(*other.items[i]);
        }
    }
    std::cout << "[Лог] Вызван конструктор копирования для SignContainer\n";
}

SignContainer::~SignContainer() {
    for (int i = 0; i < size; ++i) {
        delete items[i];
    }
    delete[] items;
    std::cout << "[Лог] Вызван деструктор для SignContainer\n";
}

int SignContainer::getSize() const {
    return size;
}

void SignContainer::insertAt(int index, const SIGN& newSign) {
    if (index < 0 || index > size) {
        throw AppException("Ошибка: позиция для вставки выходит за границы списка.");
    }

    SIGN** temp = new SIGN*[size + 1];
    for (int i = 0; i < index; ++i) {
        temp[i] = items[i];
    }
    temp[index] = new SIGN(newSign);
    for (int i = index; i < size; ++i) {
        temp[i + 1] = items[i];
    }

    delete[] items;
    items = temp;
    ++size;
}

void SignContainer::removeAt(int index) {
    if (size == 0) {
        throw AppException("Ошибка: список пуст, удалять нечего.");
    }
    if (index < 0 || index >= size) {
        throw AppException("Ошибка: неверный индекс для удаления.");
    }

    delete items[index];
    SIGN** temp = (size - 1 > 0) ? new SIGN*[size - 1] : nullptr;

    for (int i = 0; i < index; ++i) {
        temp[i] = items[i];
    }
    for (int i = index + 1; i < size; ++i) {
        temp[i - 1] = items[i];
    }

    delete[] items;
    items = temp;
    --size;
}

void SignContainer::editAt(int index) {
    if (index < 0 || index >= size) {
        throw AppException("Ошибка: запись с таким номером не найдена.");
    }

    std::cout << "Текущие данные: " << *items[index] << "\n";
    std::cout << "Что изменить? 1 - ФИ, 2 - Знак зодиака, 3 - Дату рождения, 4 - Всё сразу: ";
    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw AppException("Ошибка: нужно ввести число от 1 до 4.");
    }

    if (choice == 1) {
        std::string name;
        std::cout << "Новые фамилия и имя: ";
        std::getline(std::cin >> std::ws, name);
        items[index]->setFullName(name);
    } else if (choice == 2) {
        std::string z;
        std::cout << "Новый знак зодиака: ";
        std::getline(std::cin >> std::ws, z);
        items[index]->setZodiac(z);
    } else if (choice == 3) {
        int d, m, y;
        std::cout << "Новая дата (день месяц год): ";
        if (!(std::cin >> d >> m >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw AppException("Ошибка ввода даты.");
        }
        items[index]->setBirthday(d, m, y);
    } else if (choice == 4) {
        std::cin >> *items[index];
    } else {
        throw AppException("Ошибка: выбран несуществующий пункт редактирования.");
    }
}

void SignContainer::sortByZodiac() {
    if (size < 2) return;
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (*items[j] > *items[j + 1]) {
                SIGN* tmp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = tmp;
            }
        }
    }
}

void SignContainer::printAll() const {
    if (size == 0) {
        std::cout << "Список записей пуст.\n";
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << "[" << i + 1 << "] " << *items[i] << "\n";
    }
}

void SignContainer::findByMonth(int month) const {
    if (month < 1 || month > 12) {
        throw AppException("Ошибка: номер месяца должен быть от 1 до 12.");
    }
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (items[i]->getMonth() == month) {
            std::cout << *items[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Людей, родившихся в " << month << "-м месяце, не найдено.\n";
    }
}

SIGN& SignContainer::operator[](int index) {
    if (index < 0 || index >= size) {
        throw AppException("Ошибка: выход за пределы массива.");
    }
    return *items[index];
}
