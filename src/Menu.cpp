#include "Menu.h"
#include "FileIO.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX //чтобы не было конфликта с std::min/std::max
#endif
#include <windows.h>
#endif

//кодировка консоли
static unsigned int g_consoleCP = 65001;

//очистка потока ввода после ошибки
static void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

//ввод чисел
static int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearCin();
            return value;
        } else {
            std::cout << "Ошибка ввода. Введите число.\n";
            clearCin();
        }
    }
}

//читает дробное число +запрос
static double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearCin();
            return value;
        } else {
            std::cout << "Ошибка ввода. Введите число.\n";
            clearCin();
        }
    }
}

//валидносиь
static bool isValidUTF8(const std::string& s) {
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            ++i;
        } else if (c < 0xC0) {
            return false;
        } else if (c < 0xE0) {
            if (i + 1 >= s.size() || (s[i + 1] & 0xC0) != 0x80) return false;
            i += 2;
        } else if (c < 0xF0) {
            if (i + 2 >= s.size() || (s[i + 1] & 0xC0) != 0x80 || (s[i + 2] & 0xC0) != 0x80) return false;
            i += 3;
        } else if (c < 0xF8) {
            if (i + 3 >= s.size() || (s[i + 1] & 0xC0) != 0x80 || (s[i + 2] & 0xC0) != 0x80 || (s[i + 3] & 0xC0) != 0x80) return false;
            i += 4;
        } else {
            return false;
        }
    }
    return true;
}

// конвертирует строку из кодировки cp в UTF-8, (тоже с стака)
static std::string toUTF8(const std::string& src, unsigned int cp) {
#ifdef _WIN32
    if (cp == CP_UTF8) return src;
    if (isValidUTF8(src)) return src;
    int wideLen = MultiByteToWideChar(cp, 0, src.c_str(), -1, nullptr, 0);
    if (wideLen <= 0) return src;
    std::vector<wchar_t> wide(wideLen);
    MultiByteToWideChar(cp, 0, src.c_str(), -1, wide.data(), wideLen);
    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), -1, nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) return src;
    std::string result(utf8Len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), -1, &result[0], utf8Len, nullptr, nullptr);
    return result;
#else
    (void)cp;
    return src;
#endif
}

//читает строку с консоли
static std::string readLine(const std::string& prompt) {
    std::string str;
    std::cout << prompt;
    std::getline(std::cin, str);
    return toUTF8(str, g_consoleCP);
}

//вывод

//одна книга
static void printBook(const Book& b) {
    std::cout << "ID: " << b.id
              << " | Название: " << b.title
              << " | Автор: " << b.author
              << " | Жанр: " << b.genre
              << " | Год: " << b.year
              << " | Копий: " << b.copies
              << " | Цена: " << std::fixed << std::setprecision(2) << b.price << "\n";
}

//список книг
static void printBooks(const std::vector<Book>& list) {
    if (list.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }
    for (size_t i = 0; i < list.size(); i++) {
        printBook(list[i]);
    }
}

//ввод книги

static Book inputBook() {
    Book b;
    b.id     = readInt("ID (целое > 0): ");
    b.title  = readLine("Название: ");
    b.author = readLine("Автор: ");
    b.genre  = readLine("Жанр: ");
    b.year   = readInt("Год издания: ");
    b.copies = readInt("Количество экземпляров: ");
    b.price  = readDouble("Цена: ");
    return b;
}

//менюшка

static void menuAdd(Library& lib) {
    Book b = inputBook();
    if (lib.addBook(b))
        std::cout << "Книга добавлена.\n";
    else
        std::cout << "Ошибка: неверные данные или ID уже существует.\n";
}

static void menuEdit(Library& lib) {
    int id = readInt("Введите ID книги для редактирования: ");
    if (!lib.idExists(id)) {
        std::cout << "Книга с таким ID не найдена.\n";
        return;
    }
    std::cout << "Введите новые данные (ID не меняется):\n";
    Book newData;
    newData.id     = id;
    newData.title  = readLine("Название: ");
    newData.author = readLine("Автор: ");
    newData.genre  = readLine("Жанр: ");
    newData.year   = readInt("Год издания: ");
    newData.copies = readInt("Количество экземпляров: ");
    newData.price  = readDouble("Цена: ");
    if (lib.editBook(id, newData))
        std::cout << "Запись обновлена.\n";
    else
        std::cout << "Ошибка при обновлении.\n";
}

static void menuRemove(Library& lib) {
    std::cout << "1. Удалить по ID\n2. Удалить по названию\n";
    int ch = readInt("Выбор: ");
    if (ch == 1) {
        int id = readInt("Введите ID книги для удаления: ");
        if (lib.removeBook(id))
            std::cout << "Книга удалена.\n";
        else
            std::cout << "Книга не найдена.\n";
    } else if (ch == 2) {
        std::string title = readLine("Введите название (частичное совпадение): ");
        if (lib.removeBook(title))
            std::cout << "Книга(и) удалена.\n";
        else
            std::cout << "Книги не найдены.\n";
    } else {
        std::cout << "Неверный пункт.\n";
    }
}

static void menuSearch(Library& lib) {
    std::cout << "1. По названию\n2. По автору\n3. По жанру\n"
              << "4. По диапазону года\n5. По диапазону цены\n";
    int ch = readInt("Выбор: ");
    if (ch == 1) {
        std::string s = readLine("Введите часть названия: ");
        printBooks(lib.findByTitle(s));
    } else if (ch == 2) {
        std::string s = readLine("Введите имя автора: ");
        printBooks(lib.findByAuthor(s));
    } else if (ch == 3) {
        std::string s = readLine("Введите жанр: ");
        printBooks(lib.findByGenre(s));
    } else if (ch == 4) {
        int from = readInt("Год от: ");
        int to   = readInt("Год до: ");
        printBooks(lib.findByYearRange(from, to));
    } else if (ch == 5) {
        double from = readDouble("Цена от: ");
        double to   = readDouble("Цена до: ");
        printBooks(lib.findByPriceRange(from, to));
    } else {
        std::cout << "Неверный пункт.\n";
    }
}

static void menuSort(Library& lib) {
    std::cout << "1. По году (возрастание)\n2. По году (убывание)\n"
              << "3. По количеству копий\n4. По названию\n5. По автору\n";
    int ch = readInt("Выбор: ");
    std::vector<Book> sorted;
    switch (ch) {
        case 1: sorted = lib.sortByYear(true);  break;
        case 2: sorted = lib.sortByYear(false); break;
        case 3: sorted = lib.sortByCopies();    break;
        case 4: sorted = lib.sortByTitle();     break;
        case 5: sorted = lib.sortByAuthor();    break;
        default:
            std::cout << "Неверный пункт.\n";
            return;
    }
    printBooks(sorted);
}

static void menuAnalytics(Library& lib) {
    std::cout << "1. Общая стоимость фонда\n"
              << "2. Книги для пополнения (<=2 шт.)\n"
              << "3. Топ-3 самых дорогих\n";
    int ch = readInt("Выбор: ");
    if (ch == 1) {
        std::cout << "Общая стоимость: "
                  << std::fixed << std::setprecision(2) << lib.totalValue() << "\n";
    } else if (ch == 2) {
        printBooks(lib.lowStock(2));
    } else if (ch == 3) {
        printBooks(lib.topMostExpensive(3));
    } else {
        std::cout << "Неверный пункт.\n";
    }
}

//главный цикл

void runMenu(Library& lib, unsigned int consoleCP) {
    g_consoleCP = consoleCP;
    while (true) {
        std::cout << "\n===== МЕНЮ БИБЛИОТЕКИ =====\n";
        std::cout << "1. Показать все книги\n";
        std::cout << "2. Добавить книгу\n";
        std::cout << "3. Редактировать книгу\n";
        std::cout << "4. Удалить книгу\n";
        std::cout << "5. Поиск / фильтрация\n";
        std::cout << "6. Сортировка\n";
        std::cout << "7. Аналитика\n";
        std::cout << "8. Сохранить в файл\n";
        std::cout << "0. Выход\n";
        int choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1:
                printBooks(lib.getBooks());
                break;
            case 2:
                menuAdd(lib);
                break;
            case 3:
                menuEdit(lib);
                break;
            case 4:
                menuRemove(lib);
                break;
            case 5:
                menuSearch(lib);
                break;
            case 6:
                menuSort(lib);
                break;
            case 7:
                menuAnalytics(lib);
                break;
            case 8:
                if (FileIO::saveToFile("data/catalog.txt", lib))
                    std::cout << "Данные сохранены в data/catalog.txt\n";
                else
                    std::cout << "Ошибка сохранения.\n";
                break;
            case 0:
                std::cout << "Выход.\n";
                return;
            default:
                std::cout << "Неизвестная команда.\n";
        }
    }
}
