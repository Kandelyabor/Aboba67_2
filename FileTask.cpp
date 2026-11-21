#include "FileTask.h"
#include "Exception.h"
#include <iostream>
#include <fstream>
#include <sstream>

void processQuotesFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw CustomException("Не удалось открыть файл для чтения: " + filename);
    }

    // Считываем весь файл в строковый поток (требование: строковые и файловые потоки)
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    std::string text = buffer.str();
    bool insideQuote = false;
    std::string currentQuote = "";
    size_t count = 0;

    std::cout << "\n--- Найденные цитаты ---\n";
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        // Поддержка стандартных кавычек '"' и типографических (« »)
        if (ch == '"' || ch == '\'' || (unsigned char)ch == 0xAB || (unsigned char)ch == 0xBB) {
            if (insideQuote) {
                // Завершение цитаты
                std::cout << "Цитата #" << ++count << ": \"" << currentQuote << "\"\n";
                currentQuote.clear();
                insideQuote = false;
            } else {
                insideQuote = true;
            }
        } else if (insideQuote) {
            currentQuote += ch;
        }
    }

    if (count == 0) {
        std::cout << "В файле не найдено предложений/цитат, заключенных в кавычки.\n";
    }
    std::cout << "------------------------\n";
}
