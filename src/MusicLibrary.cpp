#include "MusicLibrary.h"

MusicLibrary::MusicLibrary() : favoritePlaylist("Favorites") {}

MusicLibrary::~MusicLibrary() {
    for (Song* song : allSongs) {
        delete song;
    }
    allSongs.clear();
    playlists.clear();
}

void MusicLibrary::addSong(Song* song) {
    if (song) {
        allSongs.push_back(song);
    }
}

void MusicLibrary::addPlaylist(const Playlist& playlist) {
    playlists.push_back(playlist);
}

Song* MusicLibrary::getSong(const std::string& filePath) const {
    for (Song* song : allSongs) {
        if (song->getFilePath() == filePath) {
            return song;
        }
    }
    return nullptr;
}

Playlist* MusicLibrary::findPlaylist(const std::string& name) {
    if (favoritePlaylist.getName() == name) {
        return const_cast<Playlist*>(&favoritePlaylist);
    }
    for (Playlist& playlist : playlists) {
        if (playlist.getName() == name) {
            return &playlist;
        }
    }
    return nullptr;
}

const Playlist* MusicLibrary::findPlaylist(const std::string& name) const {
    if (favoritePlaylist.getName() == name) {
        return &favoritePlaylist;
    }
    for (const Playlist& playlist : playlists) {
        if (playlist.getName() == name) {
            return &playlist;
        }
    }
    return nullptr;
}

const std::vector<Song*>& MusicLibrary::getAllSongs() const { return allSongs; }

const std::vector<Playlist>& MusicLibrary::getPlaylists() const { return playlists; }

std::vector<Song*> MusicLibrary::filterByArtist(const std::string& artist) const {
    std::vector<Song*> result;
    for (Song* song : allSongs) {
        if (song->getArtist() == artist) {
            result.push_back(song);
        }
    }
    return result;
}

std::vector<Song*> MusicLibrary::filterByAlbum(const std::string& album) const {
    std::vector<Song*> result;
    for (Song* song : allSongs) {
        if (song->getAlbum() == album) {
            result.push_back(song);
        }
    }
    return result;
}

void MusicLibrary::refreshFavorites() {
    favoritePlaylist.clear();
    for (Song* song : allSongs) {
        if (song && song->isFavorite()) {
            favoritePlaylist.addSong(song);
        }
    }
}

const Playlist& MusicLibrary::getFavoritesPlaylist() const {
    return favoritePlaylist;
}

const Playlist* MusicLibrary::findPlaylistContaining(const Song* song) const {
    if (!song) {
        return nullptr;
    }
    for (const Playlist& playlist : playlists) {
        for (Song* playlistSong : playlist.getSongs()) {
            if (playlistSong == song) {
                return &playlist;
            }
        }
    }
    return nullptr;
}
