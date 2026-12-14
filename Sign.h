#ifndef SIGN_H
#define SIGN_H

#include <iostream>
#include <string>

// класс для хранения данных о человеке и его знаке зодиака
class SIGN {
private:
    std::string fullName;
    std::string zodiac;
    int birthday[3]; // день, месяц, год

    void validateDate(int d, int m, int y) const;

public:
    // конструкторы и деструктор
    SIGN();
    SIGN(const std::string& name, const std::string& z, int d, int m, int y);
    SIGN(const SIGN& other);
    ~SIGN();

    // геттеры
    std::string getFullName() const;
    std::string getZodiac() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // сеттеры
    void setFullName(const std::string& name);
    void setZodiac(const std::string& z);
    void setBirthday(int d, int m, int y);

    // перегруженные операторы присваивания, сравнения и потокового ввода вывода
    SIGN& operator=(const SIGN& other);
    bool operator>(const SIGN& other) const;
    bool operator<(const SIGN& other) const;

    friend std::ostream& operator<<(std::ostream& out, const SIGN& obj);
    friend std::istream& operator>>(std::istream& in, SIGN& obj);
};

#endif
