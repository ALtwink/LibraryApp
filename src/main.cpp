#include <iostream>
#include "Library.h"
#include "FileIO.h"
#include "Menu.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main() {
    //анти крокозябра
#ifdef _WIN32
    UINT originalCP = GetConsoleCP();
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::cout << "=== Библиотечный учёт ===\n";

    Library lib;

    if (FileIO::loadFromFile("data/catalog.txt", lib)) {
        std::cout << "Каталог загружен. Книг: " << lib.getBooks().size() << "\n";
    } else {
        std::cout << "Файл не найден или повреждён. Начнём с пустого каталога.\n";
    }

#ifdef _WIN32
    runMenu(lib, originalCP);
#else
    runMenu(lib);
#endif

    return 0;
}
