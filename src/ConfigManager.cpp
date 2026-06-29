#include "ConfigManager.h"

#include <fstream>
#include <sstream>

namespace {
std::string playbackModeToString(PlaybackMode mode) {
    switch (mode) {
    case NO_REPEAT:
        return "NO_REPEAT";
    case REPEAT_ONE:
        return "REPEAT_ONE";
    case REPEAT_ALL:
        return "REPEAT_ALL";
    case SHUFFLE:
        return "SHUFFLE";
    default:
        return "NO_REPEAT";
    }
}

PlaybackMode playbackModeFromString(const std::string& value) {
    if (value == "REPEAT_ONE") {
        return REPEAT_ONE;
    }
    if (value == "REPEAT_ALL") {
        return REPEAT_ALL;
    }
    if (value == "SHUFFLE") {
        return SHUFFLE;
    }
    return NO_REPEAT;
}

void trim(std::string& text) {
    while (!text.empty() && (text.back() == '\r' || text.back() == ' ' || text.back() == '\t')) {
        text.pop_back();
    }
    std::size_t start = 0;
    while (start < text.size() && (text[start] == ' ' || text[start] == '\t')) {
        ++start;
    }
    if (start > 0) {
        text = text.substr(start);
    }
}

// Serialize vector of strings as pipe-separated values
std::string serializeStringList(const std::vector<std::string>& list) {
    if (list.empty()) {
        return "";
    }
    std::string result;
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (i > 0) {
            result += "|";
        }
        result += list[i];
    }
    return result;
}

// Deserialize pipe-separated values into vector of strings
std::vector<std::string> deserializeStringList(const std::string& value) {
    std::vector<std::string> result;
    if (value.empty()) {
        return result;
    }
    std::string item;
    for (char c : value) {
        if (c == '|') {
            if (!item.empty()) {
                result.push_back(item);
                item.clear();
            }
        } else {
            item += c;
        }
    }
    if (!item.empty()) {
        result.push_back(item);
    }
    return result;
}

// Serialize map of string -> int as pipe-separated colon-delimited pairs
std::string serializePlayCounts(const std::map<std::string, int>& counts) {
    if (counts.empty()) {
        return "";
    }
    std::string result;
    bool first = true;
    for (const auto& pair : counts) {
        if (!first) {
            result += "|";
        }
        result += pair.first + ":" + std::to_string(pair.second);
        first = false;
    }
    return result;
}

// Deserialize pipe-separated colon-delimited pairs into map
std::map<std::string, int> deserializePlayCounts(const std::string& value) {
    std::map<std::string, int> result;
    if (value.empty()) {
        return result;
    }
    std::string item;
    for (char c : value) {
        if (c == '|') {
            if (!item.empty()) {
                std::size_t colonPos = item.find(':');
                if (colonPos != std::string::npos) {
                    std::string path = item.substr(0, colonPos);
                    std::string countStr = item.substr(colonPos + 1);
                    try {
                        int count = std::stoi(countStr);
                        result[path] = count;
                    } catch (...) {
                        // Skip invalid entries
                    }
                }
                item.clear();
            }
        } else {
            item += c;
        }
    }
    if (!item.empty()) {
        std::size_t colonPos = item.find(':');
        if (colonPos != std::string::npos) {
            std::string path = item.substr(0, colonPos);
            std::string countStr = item.substr(colonPos + 1);
            try {
                int count = std::stoi(countStr);
                result[path] = count;
            } catch (...) {
                // Skip invalid entries
            }
        }
    }
    return result;
}
} // namespace

bool ConfigManager::load(AppSettings& settings, const std::string& configPath) {
    std::ifstream file(configPath);
    if (!file.is_open()) {
        settings.activePlaylist.clear();
        settings.playbackMode = NO_REPEAT;
        settings.lastSong.clear();
        settings.favorites.clear();
        settings.playHistory.clear();
        settings.playCounts.clear();
        return false;
    }

    settings.favorites.clear();
    settings.playHistory.clear();
    settings.playCounts.clear();

    std::string line;
    while (std::getline(file, line)) {
        trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, separator);
        std::string value = line.substr(separator + 1);
        trim(key);
        trim(value);

        if (key == "active_playlist") {
            settings.activePlaylist = value;
        } else if (key == "playback_mode") {
            settings.playbackMode = playbackModeFromString(value);
        } else if (key == "last_song") {
            settings.lastSong = value;
        } else if (key == "favorites") {
            settings.favorites = deserializeStringList(value);
        } else if (key == "play_history") {
            settings.playHistory = deserializeStringList(value);
        } else if (key == "play_counts") {
            settings.playCounts = deserializePlayCounts(value);
        }
    }

    return true;
}

bool ConfigManager::save(const AppSettings& settings, const std::string& configPath) {
    std::ofstream file(configPath);
    if (!file.is_open()) {
        return false;
    }

    file << "active_playlist=" << settings.activePlaylist << '\n';
    file << "playback_mode=" << playbackModeToString(settings.playbackMode) << '\n';
    file << "last_song=" << settings.lastSong << '\n';
    file << "favorites=" << serializeStringList(settings.favorites) << '\n';
    file << "play_history=" << serializeStringList(settings.playHistory) << '\n';
    file << "play_counts=" << serializePlayCounts(settings.playCounts) << '\n';
    return true;
}
