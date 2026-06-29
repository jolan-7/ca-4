#include "PlaylistViewScreen.h"

#include "AddSongScreen.h"
#include "Application.h"
#include "BrowseFileScreen.h"
#include "FilterScreen.h"
#include "InputHandler.h"
#include "NowPlayingScreen.h"
#include "Playlist.h"
#include "PlaylistViewState.h"
#include "Song.h"
#include "UIRenderer.h"

#include <iomanip>
#include <iostream>
#include <sstream>

PlaylistViewScreen::PlaylistViewScreen(Application& application) : app(application) {}

void PlaylistViewScreen::renderSortSubmenu() {
    // Present sort options inline without clearing the whole screen
    UIRenderer::printLine("Sort options:");
    UIRenderer::printLine("1. Title (A-Z)");
    UIRenderer::printLine("2. Artist (A-Z)");
    UIRenderer::printLine("3. Album (A-Z)");
    UIRenderer::printLine("4. Year (Ascending)");
    UIRenderer::printLine("5. Year (Descending)");
    UIRenderer::printLine("6. Duration (Shortest to Longest)");
    UIRenderer::printLine("0. Cancel");

    const int choice = InputHandler::readMenuChoice(0, 6);
    PlaylistViewState& state = app.getPlaylistViewState();

    switch (choice) {
    case 1:
        state.setSortCriterion(SortCriterion::TITLE);
        break;
    case 2:
        state.setSortCriterion(SortCriterion::ARTIST);
        break;
    case 3:
        state.setSortCriterion(SortCriterion::ALBUM);
        break;
    case 4:
        state.setSortCriterion(SortCriterion::YEAR_ASC);
        break;
    case 5:
        state.setSortCriterion(SortCriterion::YEAR_DESC);
        break;
    case 6:
        state.setSortCriterion(SortCriterion::DURATION);
        break;
    case 0:
    default:
        break;
    }
}

void PlaylistViewScreen::renderSongTable(const std::vector<Song*>& songs) {
    std::cout << std::left
              << std::setw(4) << "#"
              << std::setw(28) << "Title"
              << std::setw(20) << "Artist"
              << std::setw(22) << "Album"
              << std::setw(6) << "Year"
              << std::setw(8) << "Time"
              << std::endl;
    std::cout << std::string(88, '-') << std::endl;

    for (std::size_t i = 0; i < songs.size(); ++i) {
        Song* song = songs[i];
        std::cout << std::left
                  << std::setw(4) << (i + 1)
                  << std::setw(28) << song->getTitle().substr(0, 27)
                  << std::setw(20) << song->getArtist().substr(0, 19)
                  << std::setw(22) << song->getAlbum().substr(0, 21)
                  << std::setw(6) << song->getYear()
                  << std::setw(8) << UIRenderer::formatDuration(song->getDuration())
                  << (song->isFavorite() ? " ♥" : "")
                  << std::endl;
    }
}

void PlaylistViewScreen::render() {
    const Playlist* playlist = app.getPlayer().getActivePlaylist();
    if (!playlist) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("BROWSE PLAYLIST", "");
        UIRenderer::printLine("No active playlist selected.");
        UIRenderer::printLine("[0] Back");
        InputHandler::readMenuChoice(0, 0);
        return;
    }

    while (true) {
        app.getPlayer().tick();

        UIRenderer::clearScreen();
        UIRenderer::drawBox("BROWSE PLAYLIST: " + playlist->getName(), "");

        const std::vector<Song*> baseSongs(playlist->getSongs().begin(), playlist->getSongs().end());
        const std::vector<Song*> visibleSongs = app.getPlaylistViewState().applyTo(baseSongs);
        const bool hasFilters = app.getPlaylistViewState().hasActiveFilter();

        if (visibleSongs.empty()) {
            UIRenderer::printLine("No tracks to display.");
        } else {
            renderSongTable(visibleSongs);
        }

        UIRenderer::printLine("");
        if (hasFilters) {
            UIRenderer::printLine("[num] play  [s] sort  [f] filter  [x] add  [a] favorite  [/] search  [0] clear");
        } else {
            UIRenderer::printLine("[num] play  [s] sort  [f] filter  [x] add  [a] favorite  [/] search  [0] back");
        }

        UIRenderer::printLine("Input:");
        const std::string input = InputHandler::readLine();

        if (input == "0") {
            if (hasFilters) {
                app.getPlaylistViewState().reset();
                continue;
            } else {
                app.getPlaylistViewState().reset();
                return;
            }
        }
        if (input == "s" || input == "S") {
            renderSortSubmenu();
            continue;
        }
        if (input == "f" || input == "F") {
            FilterScreen filterScreen(app);
            filterScreen.render();
            continue;
        }
        if (input == "/" ) {
            UIRenderer::printLine("Search query (empty clears filter):");
            const std::string query = InputHandler::readLine();
            app.getPlaylistViewState().setSearchQuery(query);
            continue;
        }
        if (input == "a" || input == "A") {
            UIRenderer::printLine("Track number to toggle favorite:");
            const std::string number = InputHandler::readLine();
            try {
                const int index = std::stoi(number);
                if (index < 1 || index > static_cast<int>(visibleSongs.size())) {
                    UIRenderer::printLine("Invalid track number.");
                    continue;
                }
                Song* selected = visibleSongs[static_cast<std::size_t>(index - 1)];
                selected->setFavorite(!selected->isFavorite());
                app.getLibrary().refreshFavorites();
                UIRenderer::printLine("Favorite toggled.");
            } catch (const std::exception&) {
                UIRenderer::printLine("Invalid input. Please enter a number.");
            }
            continue;
        }
        if (input == "x" || input == "X") {
            AddSongScreen addScreen(app);
            addScreen.render();
            // Refresh playlist reference since it might have changed
            continue;
        }
        

        try {
            const int index = std::stoi(input);
            if (index < 1 || index > static_cast<int>(visibleSongs.size())) {
                UIRenderer::printLine("Invalid choice. Please try again.");
                continue;
            }

            Song* selected = visibleSongs[static_cast<std::size_t>(index - 1)];
            const auto& original = playlist->getSongs();
            std::size_t originalIndex = 0;
            for (std::size_t i = 0; i < original.size(); ++i) {
                if (original[i] == selected) {
                    originalIndex = i;
                    break;
                }
            }

            if (original.empty()) {
                UIRenderer::printLine("Playlist is empty.");
                continue;
            }

            // Diagnostic: show which file/path is being loaded
            UIRenderer::printLine("Loading: " + selected->getTitle() + "  (" + selected->getFilePath() + ")");
            app.getPlayer().setCurrentSong(selected, originalIndex);
            app.getPlayer().play();

            const std::string errorPath = app.getPlayer().takeLoadError();
            if (!errorPath.empty()) {
                UIRenderer::printLine("[Error] Could not load audio file: " + errorPath);
                UIRenderer::printLine("Press Enter to continue...");
                InputHandler::readLine();
                continue; // stay in playlist view instead of opening Now Playing when load failed
            }

            // If playback did not start (current song null), show message and continue
            if (app.getPlayer().getCurrentSong() == nullptr) {
                UIRenderer::printLine("No playable song selected. Press Enter to continue...");
                InputHandler::readLine();
                continue;
            }

            app.updateLastSong(app.getPlayer().getLastSongPath());

            NowPlayingScreen nowPlaying(app);
            nowPlaying.render();
        } catch (const std::exception&) {
            UIRenderer::printLine("Invalid choice. Please try again.");
        }
    }
}
