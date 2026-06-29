#include "Playlist.h"

#include "Song.h"

Playlist::Playlist() : name("Favorites") {}

Playlist::Playlist(const std::string& name) : name(name) {}

std::string Playlist::getName() const { return name; }

const std::vector<Song*>& Playlist::getSongs() const { return songs; }

std::size_t Playlist::getSongCount() const { return songs.size(); }

void Playlist::addSong(Song* song) {
    if (song) {
        songs.push_back(song);
    }
}

void Playlist::clear() { songs.clear(); }
