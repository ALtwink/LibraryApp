#ifndef FILEIO_H
#define FILEIO_H
#include <string>
#include "Library.h"

class FileIO {
public:
    static bool loadFromFile(const std::string& filepath, Library& lib);
    static bool saveToFile(const std::string& filepath, const Library& lib);
};

#endif