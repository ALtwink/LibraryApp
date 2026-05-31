#include "FileIO.h"
#include <fstream>
#include <sstream>
#include <iostream>
 
// чтобы если в названии книги есть запятая всё не ломалось и кучка экранирования
static std::string quoteField(const std::string& field) {
    if (field.find(',') == std::string::npos &&
        field.find('"') == std::string::npos &&
        field.find('\n') == std::string::npos) {
        return field;
    }
    std::string escaped = "\"";
    for (char c : field) {
        if (c == '"')
            escaped += "\"\"";
        else
            escaped += c;
    }
    escaped += '"';
    return escaped;
}
static std::string unquoteField(const std::string& field) {
    if (field.size() < 2 || field.front() != '"' || field.back() != '"')
        return field; // не в кавычках — возвращаем как есть
    std::string inner = field.substr(1, field.size() - 2);
    std::string result;
    for (size_t i = 0; i < inner.size(); ++i) {
        if (inner[i] == '"' && i + 1 < inner.size() && inner[i + 1] == '"') {
            result += '"';
            ++i; 
        } else {
            result += inner[i];
        }
    }
    return result;
}
static std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes; // открыли/закрыли кавычки
            current += c;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(unquoteField(current));
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(unquoteField(current));
    return fields;
}
//загр/сохр
bool FileIO::loadFromFile(const std::string& filepath, Library& lib) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл: " << filepath << std::endl;
        return false;
    }
    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;

        Book b;
        try {
            std::vector<std::string> fields = splitCSV(line);
            if (fields.size() < 7) {
                std::cerr << "Ошибка в строке " << lineNum
                          << ": недостаточно полей. Пропускаем." << std::endl;
                continue;
            }
            //парсинг
            b.id     = std::stoi(fields[0]);
            b.title  = fields[1];
            b.author = fields[2];
            b.genre  = fields[3];
            b.year   = std::stoi(fields[4]);
            b.copies = std::stoi(fields[5]);
            b.price  = std::stod(fields[6]);
        } catch (...) {
            std::cerr << "Ошибка в строке " << lineNum << ". Пропускаем." << std::endl;
            continue;
        }
        if (!lib.addBook(b)) {
            std::cerr << "Не удалось добавить книгу (ID " << b.id
                      << ") из строки " << lineNum << std::endl;
        }
    }
    file.close();
    return true;
}

bool FileIO::saveToFile(const std::string& filepath, const Library& lib) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл для записи: " << filepath << std::endl;
        return false;
    }
    const std::vector<Book>& books = lib.getBooks();
    for (int i = 0; i < (int)books.size(); i++) {
        const Book& b = books[i];
        file << b.id << ","
             << quoteField(b.title) << ","
             << quoteField(b.author) << ","
             << quoteField(b.genre) << ","
             << b.year << ","
             << b.copies << ","
             << b.price << "\n";
    }
    file.close();
    return true;
}
