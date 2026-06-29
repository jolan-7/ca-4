#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <vector>

class Song;

class Playlist {
private:
    std::string name;
    std::vector<Song*> songs; // Non-owning pointers; songs owned by MusicLibrary

public:
    Playlist();
    explicit Playlist(const std::string& name);

    std::string getName() const;
    const std::vector<Song*>& getSongs() const;
    std::size_t getSongCount() const;

    void addSong(Song* song);
    void clear();
};

#endif
