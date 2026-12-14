#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <string>

// собственный класс исключений для обработки ошибок в программе
class AppException {
private:
    std::string message;
public:
    explicit AppException(const std::string& msg) : message(msg) {}
    std::string what() const {
        return message;
    }
};

#endif
