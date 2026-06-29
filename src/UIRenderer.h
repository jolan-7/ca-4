#ifndef UIRENDERER_H
#define UIRENDERER_H

#include <string>

class UIRenderer {
public:
    static void clearScreen();
    static void printLine(const std::string& text);
    static void drawBox(const std::string& title, const std::string& content);
    static void moveCursorUp(int lines);
    static void moveCursorDown(int lines);
    static void clearLine();
    static std::string formatDuration(int totalSeconds);
};

#endif
