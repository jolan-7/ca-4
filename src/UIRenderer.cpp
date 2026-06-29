#include "UIRenderer.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

void UIRenderer::clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void UIRenderer::printLine(const std::string& text) {
    std::cout << text << std::endl;
}

void UIRenderer::moveCursorUp(int lines) {
    if (lines <= 0) return;
    std::cout << "\x1b[" << lines << "A";
}

void UIRenderer::moveCursorDown(int lines) {
    if (lines <= 0) return;
    std::cout << "\x1b[" << lines << "B";
}

void UIRenderer::clearLine() {
    std::cout << "\x1b[2K\r";
}

void UIRenderer::drawBox(const std::string& title, const std::string& content) {
    std::cout << "========================================" << std::endl;
    std::cout << "  " << title << std::endl;
    std::cout << "========================================" << std::endl;
    if (!content.empty()) {
        std::cout << content << std::endl;
    }
}

std::string UIRenderer::formatDuration(int totalSeconds) {
    if (totalSeconds < 0) {
        totalSeconds = 0;
    }
    const int minutes = totalSeconds / 60;
    const int seconds = totalSeconds % 60;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << minutes << ':'
        << std::setfill('0') << std::setw(2) << seconds;
    return oss.str();
}
