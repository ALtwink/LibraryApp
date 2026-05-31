#include "Library.h"
#include <algorithm>
#include <cctype>

// нашёл на стаковерфлоу, без этого русские буквы не сравниваются правильно (нужно для регистронезависимого поиска и сортировки по алфавиту)
static std::string toLowerUTF8(const std::string& str) {
    std::string result;
    size_t i = 0;
    while (i < str.size()) {
        unsigned char c = static_cast<unsigned char>(str[i]);
        if (c < 0x80) {
            result += static_cast<char>(std::tolower(c));
            ++i;
        } else if (c == 0xD0 && i + 1 < str.size()) {
            unsigned char c1 = static_cast<unsigned char>(str[i + 1]);
            if (c1 >= 0x90 && c1 <= 0x9F) {         //А П -> а п
                result += static_cast<char>(0xD0);
                result += static_cast<char>(c1 + 0x20);
            } else if (c1 >= 0xA0 && c1 <= 0xAF) {  //Р Я -> р я
                result += static_cast<char>(0xD1);
                result += static_cast<char>(c1 - 0x20);
            } else if (c1 == 0x81) {                 //Ё -> ё
                result += static_cast<char>(0xD1);
                result += static_cast<char>(0x91);
            } else {
                result += str[i];
                result += str[i + 1];
            }
            i += 2;
        } else {
            if (i + 1 < str.size() && (c & 0xE0) == 0xC0) {
                result += str[i];
                result += str[i + 1];
                i += 2;
            } else {
                result += str[i];
                ++i;
            }
        }
    }
    return result;
}

//проверк содержит ли str подстроку substr (без учёта регистра)
static bool containsIgnoreCase(const std::string& str, const std::string& substr) {
    std::string lowStr = toLowerUTF8(str);
    std::string lowSub = toLowerUTF8(substr);
    return lowStr.find(lowSub) != std::string::npos;
}
static bool lessIgnoreCase(const std::string& a, const std::string& b) {
    return toLowerUTF8(a) < toLowerUTF8(b);
}
//CRUD 
bool Library::addBook(const Book& book) {
    //анти дурак
    if (book.id <= 0 || book.year <= 0 || book.copies < 0 || book.price < 0.0)
        return false;
    if (book.title.empty() || book.author.empty() || book.genre.empty())
        return false;
    // ID не должен повторяться
    if (idExists(book.id))
        return false;
    books.push_back(book);
    return true;
}

bool Library::editBook(int id, const Book& newData) {
    int index = -1;
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].id == id) {
            index = i;
            break;
        }
    }
    if (index == -1) return false;

    // валидация новых данных
    if (newData.year <= 0 || newData.copies < 0 || newData.price < 0.0)
        return false;
    if (newData.title.empty() || newData.author.empty() || newData.genre.empty())
        return false;

    // обновляшка полёф
    books[index].title  = newData.title;
    books[index].author = newData.author;
    books[index].genre  = newData.genre;
    books[index].year   = newData.year;
    books[index].copies = newData.copies;
    books[index].price  = newData.price;
    return true;
}

bool Library::removeBook(int id) {
    // дэлит по айдишке
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].id == id) {
            books.erase(books.begin() + i);
            return true;
        }
    }
    return false;
}

bool Library::removeBook(const std::string& title) {
    // удаляшка всех книг, где в названии есть title
    bool removed = false;
    int i = 0;
    while (i < (int)books.size()) {
        if (containsIgnoreCase(books[i].title, title)) {
            books.erase(books.begin() + i);
            removed = true;
            // не поднимаю i, следующий элемент сдвинулся на место текущего
        } else {
            i++;
        }
    }
    return removed;
}

//поиск

std::vector<Book> Library::findByTitle(const std::string& partial) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (containsIgnoreCase(books[i].title, partial))
            result.push_back(books[i]);
    }
    return result;
}

std::vector<Book> Library::findByAuthor(const std::string& author) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (containsIgnoreCase(books[i].author, author))
            result.push_back(books[i]);
    }
    return result;
}

std::vector<Book> Library::findByGenre(const std::string& genre) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (containsIgnoreCase(books[i].genre, genre))
            result.push_back(books[i]);
    }
    return result;
}

std::vector<Book> Library::findByYearRange(int from, int to) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].year >= from && books[i].year <= to)
            result.push_back(books[i]);
    }
    return result;
}

std::vector<Book> Library::findByPriceRange(double from, double to) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].price >= from && books[i].price <= to)
            result.push_back(books[i]);
    }
    return result;
}

//сортировка

std::vector<Book> Library::sortByYear(bool ascending) {
    std::vector<Book> sorted = books;
    // пузырьком долго, будет std::sort он шустрее
    std::sort(sorted.begin(), sorted.end(),
              [ascending](const Book& a, const Book& b) {
                  return ascending ? (a.year < b.year) : (a.year > b.year);
              });
    return sorted;
}


std::vector<Book> Library::sortByCopies() {
    std::vector<Book> sorted = books;
    std::sort(sorted.begin(), sorted.end(),
              [](const Book& a, const Book& b) { return a.copies < b.copies; });
    return sorted;
}

std::vector<Book> Library::sortByTitle() {
    std::vector<Book> sorted = books;
    std::sort(sorted.begin(), sorted.end(),
              [](const Book& a, const Book& b) { return lessIgnoreCase(a.title, b.title); });
    return sorted;
}

std::vector<Book> Library::sortByAuthor() {
    std::vector<Book> sorted = books;
    std::sort(sorted.begin(), sorted.end(),
              [](const Book& a, const Book& b) { return lessIgnoreCase(a.author, b.author); });
    return sorted;
}

//аналитика

double Library::totalValue() {
    double sum = 0.0;
    for (int i = 0; i < (int)books.size(); i++) {
        sum += books[i].price * books[i].copies;
    }
    return sum;
}

std::vector<Book> Library::lowStock(int threshold) {
    std::vector<Book> result;
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].copies <= threshold)
            result.push_back(books[i]);
    }
    return result;
}

std::vector<Book> Library::topMostExpensive(int count) {
    //сортирую по убыванию цены
    std::vector<Book> sorted = books;
    std::sort(sorted.begin(), sorted.end(),
              [](const Book& a, const Book& b) { return a.price > b.price; });
    if ((int)sorted.size() > count)
        sorted.resize(count);
    return sorted;
}

bool Library::idExists(int id) {
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].id == id)
            return true;
    }
    return false;
}
