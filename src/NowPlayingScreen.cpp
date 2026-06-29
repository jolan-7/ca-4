#include "NowPlayingScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "Player.h"
#include "Song.h"
#include "UIRenderer.h"

#include <chrono>
#include <thread>

namespace {
std::string playbackModeLabel(PlaybackMode mode) {
    switch (mode) {
    case NO_REPEAT:
        return "NO_REPEAT";
    case REPEAT_ONE:
        return "REPEAT_ONE";
    case REPEAT_ALL:
        return "REPEAT_ALL";
    case SHUFFLE:
        return "SHUFFLE";
    default:
        return "UNKNOWN";
    }
}

std::string stateLabel(PlaybackState state) {
    switch (state) {
    case PLAYING:
        return "> PLAYING";
    case PAUSED:
        return "|| PAUSED";
    case STOPPED:
        return "[] STOPPED";
    default:
        return "UNKNOWN";
    }
}
} // namespace

NowPlayingScreen::NowPlayingScreen(Application& application) : app(application) {}

void NowPlayingScreen::render() {
    bool initialRender = true;
    Song* lastRenderedSong = nullptr;
    PlaybackState lastRenderedState = STOPPED;
    PlaybackMode lastRenderedMode = NO_REPEAT;
    int lastRenderedPlayCount = -1;
    bool lastRenderedFavorite = false;

    while (true) {
        app.getPlayer().tick();

        Player& player = app.getPlayer();
        Song* current = player.getCurrentSong();

        if (!current) {
            UIRenderer::clearScreen();
            UIRenderer::drawBox("NOW PLAYING", "");
            UIRenderer::printLine("No song selected.");
            UIRenderer::printLine("");
            UIRenderer::printLine("[q] Back");
            const std::string choice = InputHandler::readLine();
            if (choice == "q" || choice == "Q" || choice == "0") {
                return;
            }
            continue;
        }

        bool needsFullRender = initialRender || current != lastRenderedSong || player.getState() != lastRenderedState || player.getMode() != lastRenderedMode || current->getPlayCount() != lastRenderedPlayCount || current->isFavorite() != lastRenderedFavorite;

        if (needsFullRender) {
            UIRenderer::clearScreen();
            UIRenderer::drawBox("NOW PLAYING", "");

            UIRenderer::printLine("Title:   " + current->getTitle());
            UIRenderer::printLine("Artist:  " + current->getArtist());
            UIRenderer::printLine("Album:   " + current->getAlbum());
            UIRenderer::printLine("Genre:   " + current->getGenre());
            UIRenderer::printLine("Year:    " + std::to_string(current->getYear()));
            UIRenderer::printLine("Duration:" + UIRenderer::formatDuration(current->getDuration()));
            UIRenderer::printLine("Plays:    " + std::to_string(current->getPlayCount()));
            UIRenderer::printLine("Favorite: " + std::string(current->isFavorite() ? "Yes" : "No"));
            UIRenderer::printLine("");
            UIRenderer::printLine("Elapsed: " + UIRenderer::formatDuration(player.getElapsedSeconds()) + " / " + UIRenderer::formatDuration(current->getDuration()));
            UIRenderer::printLine("");
            UIRenderer::printLine("Status:  " + stateLabel(player.getState()));
            UIRenderer::printLine("Mode:    " + playbackModeLabel(player.getMode()));

            if (player.getActivePlaylist()) {
                UIRenderer::printLine("Playlist:" + player.getActivePlaylist()->getName());
            } else {
                UIRenderer::printLine("Playlist:(none)");
            }

            UIRenderer::printLine("");
            UIRenderer::printLine("[p] Pause/Resume  [n] Next  [b] Prev  [s] Stop  [<-]/[->] Seek -/+10s  [f] Toggle Favorite  [q] Quit");

            lastRenderedSong = current;
            lastRenderedState = player.getState();
            lastRenderedMode = player.getMode();
            lastRenderedPlayCount = current->getPlayCount();
            lastRenderedFavorite = current->isFavorite();
            initialRender = false;
        } else {
            const int elapsed = player.getElapsedSeconds();
            UIRenderer::moveCursorUp(7);
            UIRenderer::clearLine();
            UIRenderer::printLine("Elapsed: " + UIRenderer::formatDuration(elapsed) + " / " + UIRenderer::formatDuration(current->getDuration()));
            UIRenderer::moveCursorDown(7);
        }

        char key = InputHandler::readKeyImmediate();
        if (key == '\0') {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        if (key == 'q' || key == 'Q') {
            return;
        }
        if (key == 'p') {
            if (player.getState() == PLAYING) {
                player.pause();
            } else if (player.getState() == PAUSED) {
                player.resume();
            } else {
                player.play();
            }
        } else if (key == 'n') {
            if (player.getActivePlaylist() && player.getActivePlaylist()->getSongs().empty()) {
                UIRenderer::printLine("Playlist is empty.");
            } else {
                player.next();
                const std::string errorPath = player.takeLoadError();
                if (!errorPath.empty()) {
                    UIRenderer::printLine("[Error] Could not load audio file: " + errorPath);
                }
                app.updateLastSong(player.getLastSongPath());
            }
        } else if (key == 'b') {
            if (player.getActivePlaylist() && player.getActivePlaylist()->getSongs().empty()) {
                UIRenderer::printLine("Playlist is empty.");
            } else {
                player.prev();
                const std::string errorPath = player.takeLoadError();
                if (!errorPath.empty()) {
                    UIRenderer::printLine("[Error] Could not load audio file: " + errorPath);
                }
                app.updateLastSong(player.getLastSongPath());
            }
        } else if (key == 's') {
            player.stop();
        } else if (key == '<') {
            player.seekBy(-10);
        } else if (key == '>') {
            player.seekBy(+10);
        } else if (key == 'f') {
            if (current) {
                current->setFavorite(!current->isFavorite());
                app.getLibrary().refreshFavorites();
            }
        }
        // loop continues to refresh immediately after handling key
    }
}
