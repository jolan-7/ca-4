#ifndef MUSICLIBRARY_H
#define MUSICLIBRARY_H

#include <string>
#include <vector>

#include "Playlist.h"
#include "Song.h"

class MusicLibrary {
private:
    std::vector<Song*> allSongs;   // Owns all Song instances
    std::vector<Playlist> playlists;
    Playlist favoritePlaylist;

public:
    MusicLibrary();
    ~MusicLibrary();

    MusicLibrary(const MusicLibrary&) = delete;
    MusicLibrary& operator=(const MusicLibrary&) = delete;

    void addSong(Song* song);
    void addPlaylist(const Playlist& playlist);

    Song* getSong(const std::string& filePath) const;
    Playlist* findPlaylist(const std::string& name);
    const Playlist* findPlaylist(const std::string& name) const;

    const std::vector<Song*>& getAllSongs() const;
    const std::vector<Playlist>& getPlaylists() const;
    const Playlist& getFavoritesPlaylist() const;

    std::vector<Song*> filterByArtist(const std::string& artist) const;
    std::vector<Song*> filterByAlbum(const std::string& album) const;
    const Playlist* findPlaylistContaining(const Song* song) const;
    void refreshFavorites();
};

#endif
