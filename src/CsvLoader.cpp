#include "CsvLoader.h"

#include "MusicLibrary.h"
#include "Song.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include <algorithm>
#include <cctype>

namespace {
bool isCriticalFieldEmpty(const std::string& title, const std::string& path) {
    return title.empty() || path.empty();
}

std::string trimCopy(std::string s) {
    // trim both ends
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
    std::size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t')) ++start;
    if (start > 0) s = s.substr(start);
    return s;
}

std::string normalizeToDataPath(const std::string& raw) {
    std::string s = trimCopy(raw);
    if (s.empty()) return s;
    // remove leading slash
    if (s.size() > 0 && (s[0] == '/' || s[0] == '\\')) {
        s = s.substr(1);
    }
    // if already starts with Data/, keep it
    if (s.rfind("Data/", 0) == 0 || s.rfind("Data\\", 0) == 0) {
        return s;
    }
    // prefix Data/
    return std::string("Data/") + s;
}
} // namespace

bool CsvLoader::load(MusicLibrary& library, const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        return false;
    }

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string title;
        std::string artist;
        std::string album;
        std::string genre;
        std::string yearStr;
        std::string durationStr;
        std::string path;

        if (!std::getline(ss, title, ',') ||
            !std::getline(ss, artist, ',') ||
            !std::getline(ss, album, ',') ||
            !std::getline(ss, genre, ',') ||
            !std::getline(ss, yearStr, ',') ||
            !std::getline(ss, durationStr, ',') ||
            !std::getline(ss, path, ',')) {
            std::cerr << "[Warning] Malformed CSV row skipped: " << line << std::endl;
            continue;
        }

        path = normalizeToDataPath(path);
        if (isCriticalFieldEmpty(title, path)) {
            std::cerr << "[Warning] CSV row missing critical fields, skipped: " << line << std::endl;
            continue;
        }

        int year = 0;
        int duration = 0;
        try {
            if (!yearStr.empty()) {
                year = std::stoi(yearStr);
            }
            if (!durationStr.empty()) {
                duration = std::stoi(durationStr);
            }
        } catch (const std::exception&) {
            std::cerr << "[Warning] Invalid numeric field in CSV row, skipped: " << line << std::endl;
            continue;
        }

        library.addSong(new Song(title, artist, album, genre, year, duration, path));
    }

    return true;
}
