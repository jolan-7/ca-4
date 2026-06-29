#include "Application.h"

#include "CsvLoader.h"
#include "ConfigManager.h"
#include "MainMenuScreen.h"
#include "M3uLoader.h"

#include <fstream>
#include <set>

Application::Application() : settings{}, running(false) {}

void Application::loadData() {
    CsvLoader::load(library);
    M3uLoader::loadAll(library);
    ConfigManager::load(settings);
}

void Application::applySettings() {
    player.setMode(settings.playbackMode);

    // Restore favorites from settings
    for (const auto& favPath : settings.favorites) {
        Song* song = library.getSong(favPath);
        if (song) {
            song->setFavorite(true);
        }
    }

    // Restore play counts from settings
    for (const auto& pair : settings.playCounts) {
        Song* song = library.getSong(pair.first);
        if (song) {
            song->setPlayCount(pair.second);
        }
    }

    // Restore play history
    playHistory = settings.playHistory;

    const Playlist* playlist = nullptr;
    if (!settings.activePlaylist.empty()) {
        playlist = library.findPlaylist(settings.activePlaylist);
    }
    if (!playlist && !library.getPlaylists().empty()) {
        playlist = &library.getPlaylists().front();
        settings.activePlaylist = playlist->getName();
    }
    if (playlist) {
        player.setActivePlaylist(playlist);
    }

    if (!settings.lastSong.empty()) {
        Song* lastSong = library.getSong(settings.lastSong);
        if (lastSong) {
            const Playlist* containing = nullptr;
            if (playlist) {
                containing = playlist;
                const auto& songs = playlist->getSongs();
                bool foundInActive = false;
                for (std::size_t index = 0; index < songs.size(); ++index) {
                    if (songs[index] == lastSong) {
                        player.setCurrentSong(lastSong, index);
                        foundInActive = true;
                        break;
                    }
                }
                if (!foundInActive) {
                    containing = library.findPlaylistContaining(lastSong);
                }
            } else {
                containing = library.findPlaylistContaining(lastSong);
            }

            if (!containing && player.getActivePlaylist()) {
                const auto& songs = player.getActivePlaylist()->getSongs();
                for (std::size_t index = 0; index < songs.size(); ++index) {
                    if (songs[index] == lastSong) {
                        player.setCurrentSong(lastSong, index);
                        break;
                    }
                }
            } else if (containing) {
                player.setActivePlaylist(containing);
                settings.activePlaylist = containing->getName();
                const auto& songs = containing->getSongs();
                for (std::size_t index = 0; index < songs.size(); ++index) {
                    if (songs[index] == lastSong) {
                        player.setCurrentSong(lastSong, index);
                        break;
                    }
                }
            }
        }
    }
}

void Application::persistSettings() {
    if (player.getActivePlaylist()) {
        settings.activePlaylist = player.getActivePlaylist()->getName();
    }
    settings.playbackMode = player.getMode();

    const std::string lastPath = player.getLastSongPath();
    if (!lastPath.empty()) {
        settings.lastSong = lastPath;
    }

    // Collect all current favorites from the library
    settings.favorites.clear();
    for (const auto* song : library.getAllSongs()) {
        if (song && song->isFavorite()) {
            settings.favorites.push_back(song->getFilePath());
        }
    }

    // Collect all current play counts from the library
    settings.playCounts.clear();
    for (const auto* song : library.getAllSongs()) {
        if (song && song->getPlayCount() > 0) {
            settings.playCounts[song->getFilePath()] = song->getPlayCount();
        }
    }

    // Save current play history
    settings.playHistory = playHistory;

    ConfigManager::save(settings);
}

void Application::addToHistory(const std::string& songPath) {
    if (songPath.empty()) {
        return;
    }
    if (!playHistory.empty() && playHistory.back() == songPath) {
        return;
    }
    playHistory.push_back(songPath);
    if (playHistory.size() > 10) {
        playHistory.erase(playHistory.begin());
    }
    // Save play history to settings
    settings.playHistory = playHistory;
}

const std::vector<std::string>& Application::getPlayHistory() const {
    return playHistory;
}

void Application::init() {
    loadData();
    applySettings();
    running = true;
}

void Application::run() {
    while (running) {
        player.tick();
        MainMenuScreen mainMenu(*this);
        mainMenu.render();
    }
}

void Application::shutdown() {
    player.stop();
    persistSettings();
    running = false;
}

MusicLibrary& Application::getLibrary() { return library; }

const MusicLibrary& Application::getLibrary() const { return library; }

Player& Application::getPlayer() { return player; }

const Player& Application::getPlayer() const { return player; }

PlaylistViewState& Application::getPlaylistViewState() { return playlistViewState; }

const PlaylistViewState& Application::getPlaylistViewState() const { return playlistViewState; }

const AppSettings& Application::getSettings() const { return settings; }

void Application::updateLastSong(const std::string& filePath) {
    if (filePath.empty()) {
        return;
    }

    settings.lastSong = filePath;
    addToHistory(filePath);
    ConfigManager::save(settings);
}

void Application::updateActivePlaylistName(const std::string& playlistName) {
    settings.activePlaylist = playlistName;
    ConfigManager::save(settings);
}

void Application::updatePlaybackMode(PlaybackMode mode) {
    player.setMode(mode);
    settings.playbackMode = mode;
    ConfigManager::save(settings);
}

void Application::reloadActivePlaylist() {
    const Playlist* active = player.getActivePlaylist();
    if (!active) {
        return;
    }

    // Find the playlist by name and reload it from disk
    Playlist* playlistToReload = library.findPlaylist(active->getName());
    if (!playlistToReload) {
        return;
    }

    // Re-read the .m3u file
    std::ifstream file("Data/Playlists/" + active->getName() + ".m3u");
    if (!file.is_open()) {
        return;
    }

    // Store old songs to preserve any non-library songs
    std::vector<Song*> oldSongs = playlistToReload->getSongs();
    playlistToReload->clear();

    std::string line;
    std::set<std::string> pathsSeen;
    while (std::getline(file, line)) {
        // Trim whitespace
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }

        if (line.empty()) {
            continue;
        }

        // Normalize to Data/ prefixed path so it matches how songs are stored
        std::string normalized = line;
        if (normalized.size() > 0 && (normalized[0] == '/' || normalized[0] == '\\')) {
            normalized = normalized.substr(1);
        }
        if (!(normalized.rfind("Data/", 0) == 0 || normalized.rfind("Data\\", 0) == 0)) {
            normalized = std::string("Data/") + normalized;
        }

        if (pathsSeen.find(normalized) != pathsSeen.end()) {
            continue; // Skip duplicates
        }
        pathsSeen.insert(normalized);

        // Try to find song in library using normalized path
        Song* song = library.getSong(normalized);
        if (song) {
            playlistToReload->addSong(song);
        } else {
            // Song not in library, but it's in the .m3u file - try to reuse old reference
            for (Song* oldSong : oldSongs) {
                if (oldSong && oldSong->getFilePath() == normalized) {
                    playlistToReload->addSong(oldSong);
                    break;
                }
            }
        }
    }
    file.close();

    // Update player's active playlist reference
    player.setActivePlaylist(playlistToReload);
}

bool Application::isRunning() const { return running; }

void Application::stop() { running = false; }
