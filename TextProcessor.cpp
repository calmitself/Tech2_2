#include "TextProcessor.h"
#include "Exception.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

TextProcessor::TextProcessor() : fileName("input.txt"), targetWord("") {
    std::cout << "[Лог] Вызван конструктор по умолчанию для TextProcessor\n";
}

TextProcessor::TextProcessor(const std::string& file, const std::string& word)
    : fileName(file), targetWord(word) {
    std::cout << "[Лог] Вызван конструктор с параметрами для TextProcessor\n";
}

TextProcessor::TextProcessor(const TextProcessor& other)
    : fileName(other.fileName), targetWord(other.targetWord) {
    std::cout << "[Лог] Вызван конструктор копирования для TextProcessor\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[Лог] Вызван деструктор для TextProcessor\n";
}

void TextProcessor::setFileName(const std::string& file) {
    if (file.empty()) {
        throw AppException("Ошибка: имя файла не может быть пустым.");
    }
    fileName = file;
}

void TextProcessor::setTargetWord(const std::string& word) {
    if (word.empty()) {
        throw AppException("Ошибка: искомое слово не может быть пустым.");
    }
    targetWord = word;
}

std::string TextProcessor::getFileName() const { return fileName; }
std::string TextProcessor::getTargetWord() const { return targetWord; }

std::string TextProcessor::toLowerCase(const std::string& str) {
    std::string res = str;
    for (size_t i = 0; i < res.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(res[i]);
        // перевод латиницы в нижний регистр
        if (c >= 'A' && c <= 'Z') {
            res[i] = static_cast<char>(c + 32);
        }
        // перевод кириллицы UTF-8 (А-Я и Ё) в нижний регистр
        if (i + 1 < res.size()) {
            unsigned char c2 = static_cast<unsigned char>(res[i + 1]);
            if (c == 0xD0 && c2 >= 0x90 && c2 <= 0x9F) {
                res[i + 1] = static_cast<char>(c2 + 0x20);
            } else if (c == 0xD0 && c2 >= 0xA0 && c2 <= 0xAF) {
                res[i] = static_cast<char>(0xD1);
                res[i + 1] = static_cast<char>(c2 - 0x20);
            } else if (c == 0xD0 && c2 == 0x81) { // Ё -> ё
                res[i] = static_cast<char>(0xD1);
                res[i + 1] = static_cast<char>(0x91);
            }
        }
    }
    return res;
}

std::string TextProcessor::cleanToken(const std::string& token) {
    std::string punct = ".,!?;:\"'()[]{}<>-—«»";
    size_t start = 0;
    while (start < token.size() && punct.find(token[start]) != std::string::npos) {
        ++start;
    }
    size_t end = token.size();
    while (end > start && punct.find(token[end - 1]) != std::string::npos) {
        --end;
    }
    return token.substr(start, end - start);
}

void TextProcessor::processFile() const {
    std::ifstream fin(fileName);
    if (!fin.is_open()) {
        throw AppException("Ошибка: не удалось открыть файл '" + fileName + "'. Проверьте путь или создайте файл.");
    }

    // считываем весь файл через строковый поток
    std::stringstream buffer;
    buffer << fin.rdbuf();
    std::string text = buffer.str();
    fin.close();

    if (text.empty()) {
        throw AppException("Ошибка: файл пуст.");
    }

    std::string searchNorm = toLowerCase(cleanToken(targetWord));
    if (searchNorm.empty()) {
        throw AppException("Ошибка: слово для поиска состоит только из знаков препинания.");
    }

    std::cout << "\nРезультат обработки текста:\n";
    std::string currentSentence;

    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch == '\r' || ch == '\n') {
            ch = ' ';
        }
        currentSentence += ch;

        // считаем символы конца предложения или конец файла
        bool isEndPunct = (ch == '.' || ch == '!' || ch == '?');
        bool isLastChar = (i + 1 == text.size());

        if (isEndPunct || isLastChar) {
            // пропускаем подряд идущие знаки препинания вроде ... или ?!
            while (i + 1 < text.size() && (text[i + 1] == '.' || text[i + 1] == '!' || text[i + 1] == '?')) {
                ++i;
                currentSentence += text[i];
            }

            // убираем ведущие пробелы у предложения
            size_t firstNonSpace = currentSentence.find_first_not_of(" \t");
            if (firstNonSpace != std::string::npos) {
                currentSentence = currentSentence.substr(firstNonSpace);

                // разбираем предложение на слова через строковый поток
                std::istringstream iss(currentSentence);
                std::string word;
                int count = 0;
                while (iss >> word) {
                    if (toLowerCase(cleanToken(word)) == searchNorm) {
                        ++count;
                    }
                }

                std::cout << currentSentence << " [Слово \"" << targetWord << "\" встретилось: " << count << " раз(а)]\n";
            }
            currentSentence.clear();
        }
    }
}
