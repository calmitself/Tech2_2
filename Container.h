#ifndef CONTAINER_H
#define CONTAINER_H

#include "Sign.h"

// динамический массив для хранения объектов SIGN без использования STL
class SignContainer {
private:
    SIGN** items;
    int size;

public:
    SignContainer();
    SignContainer(const SignContainer& other);
    ~SignContainer();

    int getSize() const;

    // добавление на любую позицию, удаление и редактирование
    void insertAt(int index, const SIGN& newSign);
    void removeAt(int index);
    void editAt(int index);

    // сортировка по знакам зодиака и поиск по месяцу рождения
    void sortByZodiac();
    void printAll() const;
    void findByMonth(int month) const;

    // перегрузка индексации для удобного доступа
    SIGN& operator[](int index);
};

#endif
