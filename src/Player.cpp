#define MINIAUDIO_IMPLEMENTATION
#include "Player.h"

#include "Playlist.h"
#include "Song.h"

#include <cstdlib>
#include <ctime>

Player::Player()
    : soundLoaded(false),
      state(STOPPED),
      mode(NO_REPEAT),
      currentSong(nullptr),
      activePlaylist(nullptr),
      currentSongIndex(0) {
    ma_engine_init(nullptr, &engine);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Player::~Player() {
    unloadSound();
    ma_engine_uninit(&engine);
}

void Player::unloadSound() {
    if (soundLoaded) {
        ma_sound_uninit(&sound);
        soundLoaded = false;
    }
}

bool Player::loadAndStart(Song* song) {
    if (!song) {
        return false;
    }

    unloadSound();

    if (ma_sound_init_from_file(&engine, song->getFilePath().c_str(), 0, nullptr, nullptr, &sound) != MA_SUCCESS) {
        lastLoadErrorPath = song->getFilePath();
        return false;
    }

    soundLoaded = true;
    ma_sound_start(&sound);
    currentSong = song;
    state = PLAYING;
    if (currentSong) {
        currentSong->incrementPlayCount();
    }
    return true;
}

std::size_t Player::resolveIndex(Song* song) const {
    if (!activePlaylist || !song) {
        return 0;
    }

    const auto& songs = activePlaylist->getSongs();
    for (std::size_t i = 0; i < songs.size(); ++i) {
        if (songs[i] == song) {
            return i;
        }
    }
    return 0;
}

std::size_t Player::pickShuffleIndex() const {
    if (!activePlaylist) {
        return 0;
    }

    const auto& songs = activePlaylist->getSongs();
    if (songs.size() <= 1) {
        return 0;
    }

    std::size_t index = currentSongIndex;
    while (index == currentSongIndex) {
        index = static_cast<std::size_t>(std::rand()) % songs.size();
    }
    return index;
}

void Player::play() {
    if (!currentSong) {
        return;
    }

    stop();
    currentSongIndex = resolveIndex(currentSong);

    if (!loadAndStart(currentSong)) {
        next();
    }
}

void Player::pause() {
    if (state == PLAYING && soundLoaded) {
        ma_sound_stop(&sound);
        state = PAUSED;
    }
}

void Player::resume() {
    if (state == PAUSED && soundLoaded) {
        ma_sound_start(&sound);
        state = PLAYING;
    }
}

void Player::stop() {
    if (soundLoaded) {
        ma_sound_stop(&sound);
        ma_sound_seek_to_pcm_frame(&sound, 0);
    }
    state = STOPPED;
}

void Player::next() {
    if (!activePlaylist || activePlaylist->getSongs().empty()) {
        return;
    }

    const auto& songs = activePlaylist->getSongs();

    if (mode == REPEAT_ONE && currentSong) {
        play();
        return;
    }

    if (mode == SHUFFLE) {
        currentSongIndex = pickShuffleIndex();
    } else {
        if (currentSong == nullptr) {
            currentSongIndex = 0;
        } else {
            ++currentSongIndex;
        }

        if (currentSongIndex >= songs.size()) {
            if (mode == REPEAT_ALL) {
                currentSongIndex = 0;
            } else {
                stop();
                currentSong = nullptr;
                return;
            }
        }
    }

    currentSong = songs[currentSongIndex];
    if (!loadAndStart(currentSong)) {
        Song* failed = currentSong;
        (void)failed;
        const std::size_t startIndex = currentSongIndex;
        do {
            if (mode == SHUFFLE) {
                currentSongIndex = pickShuffleIndex();
            } else {
                ++currentSongIndex;
                if (currentSongIndex >= songs.size()) {
                    if (mode == REPEAT_ALL) {
                        currentSongIndex = 0;
                    } else {
                        stop();
                        currentSong = nullptr;
                        return;
                    }
                }
            }
            currentSong = songs[currentSongIndex];
        } while (currentSongIndex != startIndex && !loadAndStart(currentSong));

        if (!soundLoaded) {
            stop();
            currentSong = nullptr;
        }
    }
}

void Player::prev() {
    if (!activePlaylist || activePlaylist->getSongs().empty()) {
        return;
    }

    const auto& songs = activePlaylist->getSongs();

    if (currentSongIndex == 0) {
        if (mode == REPEAT_ALL) {
            currentSongIndex = songs.size() - 1;
        } else {
            currentSongIndex = 0;
        }
    } else {
        --currentSongIndex;
    }

    currentSong = songs[currentSongIndex];
    if (!loadAndStart(currentSong)) {
        next();
    }
}

void Player::tick() {
    if (state == PLAYING && soundLoaded && ma_sound_at_end(&sound)) {
        next();
    }
}

void Player::seekBy(int seconds) {
    if (!soundLoaded || state == STOPPED || currentSong == nullptr) {
        return;
    }

    ma_uint64 cursorFrames = 0;
    ma_uint64 lengthFrames = 0;
    ma_sound_get_cursor_in_pcm_frames(&sound, &cursorFrames);
    ma_sound_get_length_in_pcm_frames(&sound, &lengthFrames);

    if (lengthFrames == 0) {
        return;
    }

    ma_uint32 sampleRate = ma_engine_get_sample_rate(&engine);
    if (sampleRate == 0) {
        return;
    }

    ma_int64 targetFrame = static_cast<ma_int64>(cursorFrames) + static_cast<ma_int64>(seconds) * static_cast<ma_int64>(sampleRate);
    if (targetFrame < 0) {
        targetFrame = 0;
    }

    if (static_cast<ma_uint64>(targetFrame) >= lengthFrames) {
        next();
        return;
    }

    ma_sound_stop(&sound);
    ma_sound_seek_to_pcm_frame(&sound, static_cast<ma_uint64>(targetFrame));
    if (state == PLAYING) {
        ma_sound_start(&sound);
    }
}

void Player::setCurrentSong(Song* song, std::size_t index) {
    currentSong = song;
    currentSongIndex = index;
}

void Player::setActivePlaylist(const Playlist* playlist) {
    stop();
    activePlaylist = playlist;
    currentSong = nullptr;
    currentSongIndex = 0;
}

PlaybackState Player::getState() const { return state; }

PlaybackMode Player::getMode() const { return mode; }

void Player::setMode(PlaybackMode newMode) { mode = newMode; }

Song* Player::getCurrentSong() const { return currentSong; }

const Playlist* Player::getActivePlaylist() const { return activePlaylist; }

std::size_t Player::getCurrentSongIndex() const { return currentSongIndex; }

int Player::getElapsedSeconds() const {
    if (!soundLoaded) {
        return 0;
    }

    ma_uint64 cursor = 0;
    ma_sound_get_cursor_in_pcm_frames(&sound, &cursor);
    ma_uint32 sampleRate = ma_engine_get_sample_rate(&engine);
    if (sampleRate == 0) {
        return 0;
    }
    return static_cast<int>(cursor / sampleRate);
}

std::string Player::getLastSongPath() const {
    if (currentSong) {
        return currentSong->getFilePath();
    }
    return {};
}

std::string Player::takeLoadError() {
    std::string error = lastLoadErrorPath;
    lastLoadErrorPath.clear();
    return error;
}
