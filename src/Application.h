#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include <vector>

#include "ConfigManager.h"
#include "MusicLibrary.h"
#include "Player.h"
#include "PlaylistViewState.h"

class Application {
private:
    MusicLibrary library;
    Player player;
    AppSettings settings;
    PlaylistViewState playlistViewState;
    std::vector<std::string> playHistory;
    bool running;

    void loadData();
    void applySettings();
    void persistSettings();
    void addToHistory(const std::string& songPath);

public:
    Application();

    void init();
    void run();
    void shutdown();

    MusicLibrary& getLibrary();
    const MusicLibrary& getLibrary() const;

    Player& getPlayer();
    const Player& getPlayer() const;

    PlaylistViewState& getPlaylistViewState();
    const PlaylistViewState& getPlaylistViewState() const;

    const AppSettings& getSettings() const;
    const std::vector<std::string>& getPlayHistory() const;
    void updateLastSong(const std::string& filePath);
    void updateActivePlaylistName(const std::string& playlistName);
    void updatePlaybackMode(PlaybackMode mode);
    void reloadActivePlaylist();

    bool isRunning() const;
    void stop();
};

#endif
