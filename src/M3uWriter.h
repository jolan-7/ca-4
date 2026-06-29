#ifndef M3UWRITER_H
#define M3UWRITER_H

#include <string>

class Song;
class Playlist;

class M3uWriter {
public:
    // Append a song to a playlist's .m3u file
    static bool appendSongToPlaylist(const Song* song, const Playlist* playlist, const std::string& playlistDir = "Data/Playlists");
};

#endif
