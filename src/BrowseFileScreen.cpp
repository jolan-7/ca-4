#include "BrowseFileScreen.h"

#include "Application.h"
#include "InputHandler.h"
#include "M3uWriter.h"
#include "Playlist.h"
#include "Song.h"
#include "UIRenderer.h"
#include "UIRendererColored.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <set>
#include <fstream>

namespace fs = std::filesystem;

#ifdef _WIN32
static std::vector<std::string> listAvailableWindowsDrives() {
    std::vector<std::string> result;
    for (char letter = 'A'; letter <= 'Z'; ++letter) {
        std::string drive = std::string(1, letter) + ":\\";
        if (fs::exists(drive)) {
            result.push_back(drive);
        }
    }
    return result;
}

static std::string chooseDrive() {
    const std::vector<std::string> drives = listAvailableWindowsDrives();
    if (drives.empty()) {
        return std::string();
    }

    while (true) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("SELECT DRIVE", "");
        UIRenderer::printLine("Available drives:");
        UIRenderer::printLine("");

        for (std::size_t i = 0; i < drives.size(); ++i) {
            UIRenderer::printLine(std::to_string(i + 1) + ". " + drives[i]);
        }

        UIRenderer::printLine("");
        UIRenderer::printLine("[0] Back");
        UIRenderer::printLine("Input:");
        const std::string input = InputHandler::readLine();

        if (input == "0") {
            return std::string();
        }

        try {
            const int choice = std::stoi(input);
            if (choice >= 1 && choice <= static_cast<int>(drives.size())) {
                return drives[static_cast<std::size_t>(choice - 1)];
            }
        } catch (const std::exception&) {
        }

        UIRenderer::printLine("Invalid choice. Press Enter to try again.");
        InputHandler::readLine();
    }
}
#endif

BrowseFileScreen::BrowseFileScreen(Application& application) : app(application) {}

bool BrowseFileScreen::isMusicFile(const std::string& filename) const {
    std::string lower = filename;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower.find(".mp3") != std::string::npos ||
           lower.find(".wav") != std::string::npos ||
           lower.find(".flac") != std::string::npos ||
           lower.find(".m4a") != std::string::npos;
}

std::vector<FileEntry> BrowseFileScreen::listDirectory(const std::string& path) {
    std::vector<FileEntry> result;

    try {
        if (!fs::exists(path)) {
            return result;
        }

        // Add parent directory option (except for root)
        if (path != "/" && path != "\\") {
            FileEntry parent;
            parent.name = ".. (Parent Directory)";
            parent.fullPath = fs::path(path).parent_path().string();
            parent.isDirectory = true;
            result.push_back(parent);
        }

        // List all entries
        for (const auto& entry : fs::directory_iterator(path)) {
            FileEntry fileEntry;
            fileEntry.fullPath = entry.path().string();
            fileEntry.isDirectory = fs::is_directory(entry);

            if (fileEntry.isDirectory) {
                fileEntry.name = "[DIR] " + entry.path().filename().string();
            } else if (isMusicFile(fileEntry.fullPath)) {
                fileEntry.name = entry.path().filename().string();
            } else {
                continue; // Skip non-music files
            }

            result.push_back(fileEntry);
        }

        // Sort: directories first, then files
        std::sort(result.begin(), result.end(), [](const FileEntry& a, const FileEntry& b) {
            if (a.isDirectory != b.isDirectory) {
                return a.isDirectory > b.isDirectory;
            }
            return a.name < b.name;
        });
    } catch (const std::exception&) {
        // Permission denied or other error - return empty
    }

    return result;
}

void BrowseFileScreen::render() {
    const Playlist* activePlaylist = app.getPlayer().getActivePlaylist();
    if (!activePlaylist) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("ADD SONG FROM DISK", "");
        UIRendererColored::printColoredLine("No active playlist selected.", UIColors::RED);
        UIRenderer::printLine("");
        UIRenderer::printLine("[0] Back");
        InputHandler::readMenuChoice(0, 0);
        return;
    }

    // Get list of songs already in playlist (by file path)
    std::set<std::string> songsInPlaylist;
    for (const Song* song : activePlaylist->getSongs()) {
        songsInPlaylist.insert(song->getFilePath());
    }

    std::string currentPath;
#ifdef _WIN32
    currentPath = chooseDrive();
    if (currentPath.empty()) {
        return;
    }
#else
    currentPath = "/home";
#endif

    while (true) {
        UIRenderer::clearScreen();
        UIRenderer::drawBox("ADD SONG FROM DISK", "");
        UIRendererColored::printColoredLine("Current Path: " + currentPath, UIColors::CYAN);
        UIRenderer::printLine("");

        entries = listDirectory(currentPath);

        if (entries.empty()) {
            UIRenderer::printLine("No files found in this directory.");
            UIRenderer::printLine("");
            UIRenderer::printLine("[0] Back");
            InputHandler::readMenuChoice(0, 0);
            return;
        }

        std::cout << std::left
                  << std::setw(4) << "#"
                  << std::setw(60) << "File/Directory"
                  << std::endl;
        std::cout << std::string(64, '-') << std::endl;

        for (std::size_t i = 0; i < entries.size(); ++i) {
            const FileEntry& entry = entries[i];
            std::string marker = "";

            // Check if song already in playlist
            if (!entry.isDirectory && songsInPlaylist.find(entry.fullPath) != songsInPlaylist.end()) {
                marker = " ✓";
            }

            std::cout << std::left
                      << std::setw(4) << (i + 1)
                      << std::setw(60) << entry.name.substr(0, 59)
                      << marker
                      << std::endl;
        }

        UIRenderer::printLine("");
        UIRenderer::printLine("[num] select  [0] back");
        UIRenderer::printLine("Input:");

        const std::string input = InputHandler::readLine();

        if (input == "0") {
            return;
        }

        try {
            const int choice = std::stoi(input);
            if (choice < 1 || choice > static_cast<int>(entries.size())) {
                UIRendererColored::printColoredLine("Invalid choice.", UIColors::RED);
                InputHandler::readLine();
                continue;
            }

            const FileEntry& selected = entries[static_cast<std::size_t>(choice - 1)];

            if (selected.isDirectory) {
                currentPath = selected.fullPath;
            } else {
                // Add music file to playlist
                if (songsInPlaylist.find(selected.fullPath) != songsInPlaylist.end()) {
                    UIRendererColored::printColoredLine("Song already in playlist.", UIColors::YELLOW);
                    InputHandler::readLine();
                    continue;
                }

                // Write to .m3u file
                std::ofstream m3uFile(
                    "Data/Playlists/" + activePlaylist->getName() + ".m3u",
                    std::ios::app
                );
                if (m3uFile.is_open()) {
                    m3uFile << selected.fullPath << '\n';
                    m3uFile.close();

                    // Reload the playlist to sync memory with disk
                    app.reloadActivePlaylist();

                    UIRendererColored::printColoredLine("✓ Song added to playlist!", UIColors::GREEN);
                    songsInPlaylist.insert(selected.fullPath);
                    InputHandler::readLine();
                } else {
                    UIRendererColored::printColoredLine("Failed to write to playlist file.", UIColors::RED);
                    InputHandler::readLine();
                }
            }
        } catch (const std::exception&) {
            UIRendererColored::printColoredLine("Invalid input.", UIColors::RED);
            InputHandler::readLine();
        }
    }
}
