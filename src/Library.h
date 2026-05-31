#ifndef LIBRARY_H
#define LIBRARY_H
#include <vector>
#include <string>
#include "Book.h"

class Library {
public:

    //CRUD
    bool addBook(const Book& book);
    bool editBook(int id, const Book& newData);
    bool removeBook(int id);
    bool removeBook(const std::string& title);

    //поиск/фильтрация
    std::vector<Book> findByTitle(const std::string& partial);
    std::vector<Book> findByAuthor(const std::string& author);
    std::vector<Book> findByGenre(const std::string& genre);
    std::vector<Book> findByYearRange(int from, int to);
    std::vector<Book> findByPriceRange(double from, double to);

    //сортировка
    std::vector<Book> sortByYear(bool ascending = true);
    std::vector<Book> sortByCopies();
    std::vector<Book> sortByTitle();
    std::vector<Book> sortByAuthor();

    //аналитика
    double totalValue();
    std::vector<Book> lowStock(int threshold = 2);
    std::vector<Book> topMostExpensive(int count = 3);

    const std::vector<Book>& getBooks() const { return books; }
    bool idExists(int id);

private:
    std::vector<Book> books;
};

#endif
