#include "SettingsScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "Player.h"
#include "UIRenderer.h"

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
} // namespace

SettingsScreen::SettingsScreen(Application& application) : app(application) {}

void SettingsScreen::render() {
    while (true) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("SETTINGS", "");

        const PlaybackMode currentMode = app.getPlayer().getMode();
        UIRenderer::printLine("Current Playback Mode: " + playbackModeLabel(currentMode));
        UIRenderer::printLine("");
        UIRenderer::printLine("1. NO_REPEAT");
        UIRenderer::printLine("2. REPEAT_ONE");
        UIRenderer::printLine("3. REPEAT_ALL");
        UIRenderer::printLine("4. SHUFFLE");
        UIRenderer::printLine("0. Back");

        const int choice = InputHandler::readMenuChoice(0, 4);
        if (choice == 0) {
            return;
        }

        PlaybackMode selected = NO_REPEAT;
        switch (choice) {
        case 1:
            selected = NO_REPEAT;
            break;
        case 2:
            selected = REPEAT_ONE;
            break;
        case 3:
            selected = REPEAT_ALL;
            break;
        case 4:
            selected = SHUFFLE;
            break;
        default:
            UIRenderer::printLine("Invalid choice. Please try again.");
            continue;
        }

        app.updatePlaybackMode(selected);
        UIRenderer::printLine("Playback mode updated.");
    }
}
