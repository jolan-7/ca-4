#include "UIRendererColored.h"

#include <iostream>
#include <string>

void UIRendererColored::printColoredLine(const std::string& text, const char* color) {
    std::cout << color << text << UIColors::RESET << std::endl;
}

void UIRendererColored::printHighlightedLine(const std::string& text, const char* fgColor, const char* bgColor) {
    std::cout << bgColor << fgColor << text << UIColors::RESET << std::endl;
}

void UIRendererColored::printMenuItem(int index, const std::string& text, bool highlighted) {
    if (highlighted) {
        std::cout << UIColors::BG_CYAN << UIColors::BLACK << " > " << index << ". " << text << " < " << UIColors::RESET << std::endl;
    } else {
        std::cout << "   " << index << ". " << text << std::endl;
    }
}
