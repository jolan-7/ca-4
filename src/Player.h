#ifndef PLAYER_H
#define PLAYER_H

#include <cstddef>
#include <string>

#include "miniaudio.h"

class Song;
class Playlist;

enum PlaybackState {
    PLAYING,
    PAUSED,
    STOPPED
};

enum PlaybackMode {
    NO_REPEAT,
    REPEAT_ONE,
    REPEAT_ALL,
    SHUFFLE
};

class Player {
private:
    ma_engine engine;
    ma_sound sound;
    bool soundLoaded;

    PlaybackState state;
    PlaybackMode mode;

    Song* currentSong;
    const Playlist* activePlaylist;
    std::size_t currentSongIndex;
    std::string lastLoadErrorPath;

    void unloadSound();
    bool loadAndStart(Song* song);
    std::size_t resolveIndex(Song* song) const;
    std::size_t pickShuffleIndex() const;

public:
    Player();
    ~Player();

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    void play();
    void pause();
    void resume();
    void stop();
    void next();
    void prev();
    void tick();
    void seekBy(int seconds);

    void setCurrentSong(Song* song, std::size_t index);
    void setActivePlaylist(const Playlist* playlist);

    PlaybackState getState() const;
    PlaybackMode getMode() const;
    void setMode(PlaybackMode mode);

    Song* getCurrentSong() const;
    const Playlist* getActivePlaylist() const;
    std::size_t getCurrentSongIndex() const;

    int getElapsedSeconds() const;
    std::string getLastSongPath() const;
    std::string takeLoadError();
};

#endif
