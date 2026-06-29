#include "FilterScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "Playlist.h"
#include "PlaylistViewState.h"
#include "Song.h"
#include "UIRenderer.h"

#include <map>
#include <sstream>
#include <vector>

FilterScreen::FilterScreen(Application& application) : app(application) {}

void FilterScreen::renderArtistFilter() {
    const Playlist* playlist = app.getPlayer().getActivePlaylist();
    if (!playlist) {
        return;
    }

    std::map<std::string, int> counts;
    for (Song* song : playlist->getSongs()) {
        ++counts[song->getArtist()];
    }

    UIRenderer::clearScreen();
    UIRenderer::drawBox("FILTER BY ARTIST", "");

    std::size_t index = 1;
    std::vector<std::string> artists;
    for (const auto& entry : counts) {
        std::ostringstream line;
        line << index << ". " << entry.first << " (" << entry.second << " songs)";
        UIRenderer::printLine(line.str());
        artists.push_back(entry.first);
        ++index;
    }

    UIRenderer::printLine("");
    UIRenderer::printLine("[0] Back");

    const int choice = InputHandler::readMenuChoice(0, static_cast<int>(artists.size()));
    if (choice == 0) {
        return;
    }

    app.getPlaylistViewState().setFilterArtist(artists[static_cast<std::size_t>(choice - 1)]);
}

void FilterScreen::renderAlbumFilter() {
    const Playlist* playlist = app.getPlayer().getActivePlaylist();
    if (!playlist) {
        return;
    }

    std::map<std::string, int> counts;
    for (Song* song : playlist->getSongs()) {
        ++counts[song->getAlbum()];
    }

    UIRenderer::clearScreen();
    UIRenderer::drawBox("FILTER BY ALBUM", "");

    std::size_t index = 1;
    std::vector<std::string> albums;
    for (const auto& entry : counts) {
        std::ostringstream line;
        line << index << ". " << entry.first << " (" << entry.second << " songs)";
        UIRenderer::printLine(line.str());
        albums.push_back(entry.first);
        ++index;
    }

    UIRenderer::printLine("");
    UIRenderer::printLine("[0] Back");

    const int choice = InputHandler::readMenuChoice(0, static_cast<int>(albums.size()));
    if (choice == 0) {
        return;
    }

    app.getPlaylistViewState().setFilterAlbum(albums[static_cast<std::size_t>(choice - 1)]);
}

void FilterScreen::render() {
    while (true) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("FILTER", "");
        UIRenderer::printLine("1. Artist");
        UIRenderer::printLine("2. Album");
        UIRenderer::printLine("0. Back");

        const int choice = InputHandler::readMenuChoice(0, 2);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            renderArtistFilter();
            return;
        }
        if (choice == 2) {
            renderAlbumFilter();
            return;
        }
    }
}
