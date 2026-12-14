#include "Sign.h"
#include "Exception.h"
#include <limits>

// проверка корректности даты рождения
void SIGN::validateDate(int d, int m, int y) const {
    if (m < 1 || m > 12) {
        throw AppException("Ошибка: месяц должен быть от 1 до 12.");
    }
    if (d < 1 || d > 31) {
        throw AppException("Ошибка: день должен быть от 1 до 31.");
    }
    if (y < 1900 || y > 2026) {
        throw AppException("Ошибка: некорректный год рождения.");
    }
}

SIGN::SIGN() : fullName("Неизвестно"), zodiac("Неизвестно") {
    birthday[0] = 1;
    birthday[1] = 1;
    birthday[2] = 2000;
    std::cout << "[Лог] Вызван конструктор по умолчанию для объекта SIGN\n";
}

SIGN::SIGN(const std::string& name, const std::string& z, int d, int m, int y)
    : fullName(name), zodiac(z) {
    validateDate(d, m, y);
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
    std::cout << "[Лог] Вызван конструктор с параметрами для объекта SIGN (" << fullName << ")\n";
}

SIGN::SIGN(const SIGN& other)
    : fullName(other.fullName), zodiac(other.zodiac) {
    for (int i = 0; i < 3; ++i) {
        birthday[i] = other.birthday[i];
    }
    std::cout << "[Лог] Вызван конструктор копирования для объекта SIGN (" << fullName << ")\n";
}

SIGN::~SIGN() {
    std::cout << "[Лог] Вызван деструктор для объекта SIGN (" << fullName << ")\n";
}

std::string SIGN::getFullName() const { return fullName; }
std::string SIGN::getZodiac() const { return zodiac; }
int SIGN::getDay() const { return birthday[0]; }
int SIGN::getMonth() const { return birthday[1]; }
int SIGN::getYear() const { return birthday[2]; }

void SIGN::setFullName(const std::string& name) {
    if (name.empty()) {
        throw AppException("Ошибка: фамилия и имя не могут быть пустыми.");
    }
    fullName = name;
}

void SIGN::setZodiac(const std::string& z) {
    if (z.empty()) {
        throw AppException("Ошибка: знак зодиака не может быть пустым.");
    }
    zodiac = z;
}

void SIGN::setBirthday(int d, int m, int y) {
    validateDate(d, m, y);
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
}

SIGN& SIGN::operator=(const SIGN& other) {
    if (this != &other) {
        fullName = other.fullName;
        zodiac = other.zodiac;
        for (int i = 0; i < 3; ++i) {
            birthday[i] = other.birthday[i];
        }
    }
    return *this;
}

bool SIGN::operator>(const SIGN& other) const {
    return zodiac > other.zodiac;
}

bool SIGN::operator<(const SIGN& other) const {
    return zodiac < other.zodiac;
}

std::ostream& operator<<(std::ostream& out, const SIGN& obj) {
    out << "ФИ: " << obj.fullName
        << " | Знак зодиака: " << obj.zodiac
        << " | Дата рождения: "
        << (obj.birthday[0] < 10 ? "0" : "") << obj.birthday[0] << "."
        << (obj.birthday[1] < 10 ? "0" : "") << obj.birthday[1] << "."
        << obj.birthday[2];
    return out;
}

std::istream& operator>>(std::istream& in, SIGN& obj) {
    std::string name, z;
    int d, m, y;

    std::cout << "Введите фамилию и имя: ";
    std::getline(in >> std::ws, name);
    if (name.empty()) {
        throw AppException("Ошибка ввода: пустая строка для имени.");
    }

    std::cout << "Введите знак зодиака: ";
    std::getline(in >> std::ws, z);
    if (z.empty()) {
        throw AppException("Ошибка ввода: пустая строка для знака зодиака.");
    }

    std::cout << "Введите день, месяц и год рождения через пробел: ";
    if (!(in >> d >> m >> y)) {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw AppException("Ошибка ввода: дата должна состоять из трех целых чисел.");
    }

    obj.setFullName(name);
    obj.setZodiac(z);
    obj.setBirthday(d, m, y);
    return in;
}
