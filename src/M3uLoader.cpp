#include "M3uLoader.h"

#include "MusicLibrary.h"
#include "Playlist.h"

#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

static std::string trim_copy(std::string s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
    std::size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t')) ++start;
    if (start > 0) s = s.substr(start);
    return s;
}

static std::string normalize_to_data_path(const std::string& raw) {
    std::string s = trim_copy(raw);
    if (s.empty()) return s;
    if (s.size() > 0 && (s[0] == '/' || s[0] == '\\')) s = s.substr(1);
    if (s.rfind("Data/", 0) == 0 || s.rfind("Data\\", 0) == 0) return s;
    return std::string("Data/") + s;
}

bool M3uLoader::loadAll(MusicLibrary& library, const std::string& directoryPath) {
    if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {
        return false;
    }

    for (const fs::directory_entry& entry : fs::directory_iterator(directoryPath)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        const fs::path filePath = entry.path();
        if (filePath.extension() != ".m3u") {
            continue;
        }

        Playlist playlist(filePath.stem().string());
        std::ifstream file(filePath);
        if (!file.is_open()) {
            continue;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            std::string normalized = normalize_to_data_path(line);
            Song* song = library.getSong(normalized);
            if (song) {
                playlist.addSong(song);
            }
        }

        library.addPlaylist(playlist);
    }

    return true;
}
