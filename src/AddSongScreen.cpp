#include "AddSongScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "M3uWriter.h"
#include "MusicLibrary.h"
#include "Playlist.h"
#include "Song.h"
#include "UIRenderer.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <set>

AddSongScreen::AddSongScreen(Application& application) : app(application) {}

void AddSongScreen::render() {
    const Playlist* activePlaylist = app.getPlayer().getActivePlaylist();
    if (!activePlaylist) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("ADD SONG TO PLAYLIST", "");
        UIRenderer::printLine("No active playlist selected.");
        UIRenderer::printLine("");
        UIRenderer::printLine("[0] Back");
        InputHandler::readMenuChoice(0, 0);
        return;
    }

    // Collect songs already in the active playlist
    std::set<const Song*> songsInPlaylist;
    for (Song* song : activePlaylist->getSongs()) {
        songsInPlaylist.insert(song);
    }

    // Get all songs from library and filter out those already in playlist
    std::vector<Song*> availableSongs;
    for (Song* song : app.getLibrary().getAllSongs()) {
        if (songsInPlaylist.find(song) == songsInPlaylist.end()) {
            availableSongs.push_back(song);
        }
    }

    if (availableSongs.empty()) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("ADD SONG TO PLAYLIST", "");
        UIRenderer::printLine("All songs are already in this playlist.");
        UIRenderer::printLine("");
        UIRenderer::printLine("[0] Back");
        InputHandler::readMenuChoice(0, 0);
        return;
    }

    UIRenderer::clearScreen();
    UIRenderer::drawBox("ADD SONG TO: " + activePlaylist->getName(), "");
    UIRenderer::printLine("");
    UIRenderer::printLine("Available songs to add:");
    UIRenderer::printLine("");

    std::cout << std::left
              << std::setw(4) << "#"
              << std::setw(30) << "Title"
              << std::setw(20) << "Artist"
              << std::setw(20) << "Album"
              << std::endl;
    std::cout << std::string(74, '-') << std::endl;

    for (std::size_t i = 0; i < availableSongs.size(); ++i) {
        Song* song = availableSongs[i];
        std::cout << std::left
                  << std::setw(4) << (i + 1)
                  << std::setw(30) << song->getTitle().substr(0, 29)
                  << std::setw(20) << song->getArtist().substr(0, 19)
                  << std::setw(20) << song->getAlbum().substr(0, 19)
                  << std::endl;
    }

    UIRenderer::printLine("");
    UIRenderer::printLine("[num] add song to playlist  [0] back");

    const int choice = InputHandler::readMenuChoice(0, static_cast<int>(availableSongs.size()));
    if (choice == 0) {
        return;
    }

    Song* selectedSong = availableSongs[static_cast<std::size_t>(choice - 1)];

    // Add to playlist in memory
    Playlist* playlistToUpdate = app.getLibrary().findPlaylist(activePlaylist->getName());
    if (playlistToUpdate) {
        playlistToUpdate->addSong(selectedSong);

        // Persist to disk
        if (M3uWriter::appendSongToPlaylist(selectedSong, activePlaylist)) {
            UIRenderer::printLine("Song added successfully!");
            // Reload to ensure in-memory matches disk
            app.reloadActivePlaylist();
        } else {
            UIRenderer::printLine("[Error] Failed to save song to playlist file.");
        }
    }

    std::string dummy;
    std::getline(std::cin, dummy);
}
