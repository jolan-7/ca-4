#include "M3uWriter.h"

#include "Playlist.h"
#include "Song.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

bool M3uWriter::appendSongToPlaylist(const Song* song, const Playlist* playlist, const std::string& playlistDir) {
    if (!song || !playlist) {
        return false;
    }

    // Construct the full path to the .m3u file
    std::string playlistPath = playlistDir + "/" + playlist->getName() + ".m3u";

    // Append the song path to the .m3u file
    std::ofstream file(playlistPath, std::ios::app);
    if (!file.is_open()) {
        return false;
    }

    file << song->getFilePath() << '\n';
    file.close();

    return true;
}
