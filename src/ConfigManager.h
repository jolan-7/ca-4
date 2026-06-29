#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <string>
#include <vector>
#include <map>

#include "Player.h"

struct AppSettings {
    std::string activePlaylist;
    PlaybackMode playbackMode;
    std::string lastSong;
    std::vector<std::string> favorites;  // List of favorite song file paths
    std::vector<std::string> playHistory;  // Play history (last 10 songs)
    std::map<std::string, int> playCounts;  // Song path -> play count mapping
};

class ConfigManager {
public:
    static constexpr const char* CONFIG_PATH = "Data/settings.cfg";

    static bool load(AppSettings& settings, const std::string& configPath = CONFIG_PATH);
    static bool save(const AppSettings& settings, const std::string& configPath = CONFIG_PATH);
};

#endif
