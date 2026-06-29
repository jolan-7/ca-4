#ifndef M3ULOADER_H
#define M3ULOADER_H

#include <string>

class MusicLibrary;

class M3uLoader {
public:
    static constexpr const char* PLAYLISTS_DIR = "Data/Playlists";

    static bool loadAll(MusicLibrary& library, const std::string& directoryPath = PLAYLISTS_DIR);
};

#endif
