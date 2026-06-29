#include "PlaylistListScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "Playlist.h"
#include "UIRenderer.h"

#include <sstream>

PlaylistListScreen::PlaylistListScreen(Application& application) : app(application) {}

void PlaylistListScreen::render() {
    UIRenderer::clearScreen();
    UIRenderer::drawBox("PLAYLISTS", "");

    app.getLibrary().refreshFavorites();
    const auto& playlists = app.getLibrary().getPlaylists();
    const Playlist& favorites = app.getLibrary().getFavoritesPlaylist();

    if (playlists.empty() && favorites.getSongCount() == 0) {
        UIRenderer::printLine("No playlists found.");
        UIRenderer::printLine("");
        UIRenderer::printLine("[0] Back");
        InputHandler::readMenuChoice(0, 0);
        return;
    }

    const Playlist* active = app.getPlayer().getActivePlaylist();
    std::size_t index = 1;

    if (favorites.getSongCount() > 0) {
        std::ostringstream line;
        line << index << ". " << favorites.getName()
             << " (" << favorites.getSongCount() << " tracks)";
        if (active && active->getName() == favorites.getName()) {
            line << " [active]";
        }
        UIRenderer::printLine(line.str());
        ++index;
    }

    for (std::size_t i = 0; i < playlists.size(); ++i) {
        std::ostringstream line;
        line << index << ". " << playlists[i].getName()
             << " (" << playlists[i].getSongCount() << " tracks)";
        if (active && active->getName() == playlists[i].getName()) {
            line << " [active]";
        }
        UIRenderer::printLine(line.str());
        ++index;
    }

    UIRenderer::printLine("");
    UIRenderer::printLine("Select a playlist index, or [0] Back");

    const int choice = InputHandler::readMenuChoice(0, static_cast<int>(playlists.size()) + (favorites.getSongCount() > 0 ? 1 : 0));
    if (choice == 0) {
        return;
    }

    const Playlist* selected = nullptr;
    if (favorites.getSongCount() > 0 && choice == 1) {
        selected = &favorites;
    } else {
        selected = &playlists[static_cast<std::size_t>(choice - 1 - (favorites.getSongCount() > 0 ? 1 : 0))];
    }

    app.getPlayer().setActivePlaylist(selected);
    app.updateActivePlaylistName(selected->getName());
}
