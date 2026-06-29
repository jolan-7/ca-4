#ifndef UIRENDERER_COLORED_H
#define UIRENDERER_COLORED_H

#include <string>

namespace UIColors {
    // ANSI Color Codes
    constexpr const char* RESET = "\x1b[0m";
    constexpr const char* BOLD = "\x1b[1m";
    constexpr const char* DIM = "\x1b[2m";
    
    // Foreground Colors
    constexpr const char* BLACK = "\x1b[30m";
    constexpr const char* RED = "\x1b[31m";
    constexpr const char* GREEN = "\x1b[32m";
    constexpr const char* YELLOW = "\x1b[33m";
    constexpr const char* BLUE = "\x1b[34m";
    constexpr const char* MAGENTA = "\x1b[35m";
    constexpr const char* CYAN = "\x1b[36m";
    constexpr const char* WHITE = "\x1b[37m";
    
    // Background Colors
    constexpr const char* BG_BLACK = "\x1b[40m";
    constexpr const char* BG_RED = "\x1b[41m";
    constexpr const char* BG_GREEN = "\x1b[42m";
    constexpr const char* BG_YELLOW = "\x1b[43m";
    constexpr const char* BG_BLUE = "\x1b[44m";
    constexpr const char* BG_MAGENTA = "\x1b[45m";
    constexpr const char* BG_CYAN = "\x1b[46m";
    constexpr const char* BG_WHITE = "\x1b[47m";
    
    // Bright Foreground Colors
    constexpr const char* BRIGHT_RED = "\x1b[91m";
    constexpr const char* BRIGHT_GREEN = "\x1b[92m";
    constexpr const char* BRIGHT_YELLOW = "\x1b[93m";
    constexpr const char* BRIGHT_BLUE = "\x1b[94m";
    constexpr const char* BRIGHT_MAGENTA = "\x1b[95m";
    constexpr const char* BRIGHT_CYAN = "\x1b[96m";
    constexpr const char* BRIGHT_WHITE = "\x1b[97m";
}

class UIRendererColored {
public:
    // Colored text with auto-reset
    static void printColoredLine(const std::string& text, const char* color);
    static void printHighlightedLine(const std::string& text, const char* fgColor, const char* bgColor);
    
    // Draw a colored menu item (with highlight option)
    static void printMenuItem(int index, const std::string& text, bool highlighted = false);
};

#endif
