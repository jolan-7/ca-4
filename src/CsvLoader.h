#ifndef CSVLOADER_H
#define CSVLOADER_H

#include <string>

class MusicLibrary;

class CsvLoader {
public:
    static constexpr const char* LIBRARY_PATH = "Data/library.csv";

    static bool load(MusicLibrary& library, const std::string& csvPath = LIBRARY_PATH);
};

#endif
