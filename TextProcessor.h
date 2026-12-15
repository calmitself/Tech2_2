#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <string>

// класс для второй части задания: работа с файловыми и строковыми потоками
class TextProcessor {
private:
    std::string fileName;
    std::string targetWord;

    // вспомогательная очистка слова от знаков препинания по краям
    static std::string cleanToken(const std::string& token);
    static std::string toLowerCase(const std::string& str);

public:
    TextProcessor();
    TextProcessor(const std::string& file, const std::string& word);
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    void setFileName(const std::string& file);
    void setTargetWord(const std::string& word);
    std::string getFileName() const;
    std::string getTargetWord() const;

    // чтение файла и подсчет вхождений слова в каждом предложении
    void processFile() const;
};

#endif
