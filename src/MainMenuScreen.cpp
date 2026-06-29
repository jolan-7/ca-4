#include "MainMenuScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "NowPlayingScreen.h"
#include "PlaylistListScreen.h"
#include "PlaylistViewScreen.h"
#include "SettingsScreen.h"
#include "Song.h"
#include "UIRenderer.h"
#include "UIRendererColored.h"

MainMenuScreen::MainMenuScreen(Application& application) : app(application) {}

void MainMenuScreen::render() {
    UIRenderer::clearScreen();
    UIRenderer::drawBox("TERMINAL MUSIC PLAYER", "");

    if (!app.getSettings().lastSong.empty()) {
        Song* lastSong = app.getLibrary().getSong(app.getSettings().lastSong);
        if (lastSong) {
            UIRendererColored::printColoredLine("Last Played: " + lastSong->getTitle() + " - " + lastSong->getArtist(), UIColors::CYAN);
            UIRenderer::printLine("");
        }
    }

    UIRendererColored::printColoredLine("1. Now Playing", UIColors::GREEN);
    UIRendererColored::printColoredLine("2. Playlists", UIColors::GREEN);
    UIRendererColored::printColoredLine("3. Browse Playlist", UIColors::GREEN);
    UIRendererColored::printColoredLine("4. Settings", UIColors::GREEN);
    UIRendererColored::printColoredLine("5. Play History", UIColors::GREEN);
    UIRendererColored::printColoredLine("0. Quit", UIColors::YELLOW);

    while (true) {
        const int choice = InputHandler::readMenuChoice(0, 8);
        if (choice == 0) {
            app.stop();
            return;
        }
        if (choice >= 1 && choice <= 5) {
            switch (choice) {
            case 1: {
                NowPlayingScreen screen(app);
                screen.render();
                break;
            }
            case 2: {
                PlaylistListScreen screen(app);
                screen.render();
                break;
            }
            case 3: {
                PlaylistViewScreen screen(app);
                screen.render();
                break;
            }
            case 4: {
                SettingsScreen screen(app);
                screen.render();
                break;
            }
            case 5: {
                UIRenderer::clearScreen();
                UIRenderer::drawBox("PLAY HISTORY", "");
                const auto& history = app.getPlayHistory();
                if (history.empty()) {
                    UIRendererColored::printColoredLine("No recently played tracks.", UIColors::YELLOW);
                } else {
                    for (std::size_t i = 0; i < history.size(); ++i) {
                        Song* song = app.getLibrary().getSong(history[i]);
                        if (song) {
                            UIRendererColored::printColoredLine(std::to_string(i + 1) + ". " + song->getTitle() + " - " + song->getArtist(), UIColors::CYAN);
                        } else {
                            UIRenderer::printLine(std::to_string(i + 1) + ". " + history[i]);
                        }
                    }
                }
                UIRenderer::printLine("");
                UIRenderer::printLine("[0] Back");
                InputHandler::readMenuChoice(0, 0);
                break;
            }
            default:
                break;
            }
            return;
        }
        UIRendererColored::printColoredLine("Invalid choice. Please try again.", UIColors::RED);
    }
}
