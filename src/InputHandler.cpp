#include "InputHandler.h"

#include "UIRenderer.h"

#include <iostream>
#include <limits>
#include <cstring>

#ifdef _WIN32
#include <conio.h>
#else
#include <fcntl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif

int InputHandler::readMenuChoice(int minValue, int maxValue) {
    while (true) {
        UIRenderer::printLine("Enter choice:");
        int choice = 0;
        if (std::cin >> choice && choice >= minValue && choice <= maxValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        UIRenderer::printLine("Invalid choice. Please try again.");
    }
}

int InputHandler::readInteger() {
    while (true) {
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        UIRenderer::printLine("Invalid choice. Please try again.");
    }
}

std::string InputHandler::readLine() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

char InputHandler::readKey() {
    std::string input;
    std::getline(std::cin, input);
    if (input.empty()) {
        return '\0';
    }
    return input[0];
}

#ifndef _WIN32
static int setTerminalRaw(bool enable) {
    static struct termios oldt;
    static bool initialized = false;
    if (!initialized) {
        if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
            return -1;
        }
        initialized = true;
    }
    struct termios newt = oldt;
    if (enable) {
        newt.c_lflag &= ~(ICANON | ECHO);
        newt.c_cc[VMIN] = 0;
        newt.c_cc[VTIME] = 0;
    }
    if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) != 0) {
        return -1;
    }
    return 0;
}
#endif

char InputHandler::readKeyImmediate() {
#ifdef _WIN32
    if (_kbhit()) {
        int c = _getch();
        if (c == 0 || c == 224) {
            int c2 = _getch();
            // Arrow keys: left=75, right=77, up=72, down=80
            if (c2 == 75) return '<';
            if (c2 == 77) return '>';
            if (c2 == 72) return '^';
            if (c2 == 80) return 'v';
            return '\0';
        }
        return static_cast<char>(c);
    }
    return '\0';
#else
    struct termios origTermios;
    if (tcgetattr(STDIN_FILENO, &origTermios) != 0) {
        return '\0';
    }

    struct termios raw = origTermios;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
        return '\0';
    }

    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    struct timeval timeout = {0, 0};
    const int ready = select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout);
    char result = '\0';
    if (ready > 0) {
        char ch;
        if (read(STDIN_FILENO, &ch, 1) == 1) {
            if (ch == '\x1B') {
                // handle escape sequences for arrows
                char seq[2];
                if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1) {
                    if (seq[0] == '[') {
                        if (seq[1] == 'D') result = '<';
                        else if (seq[1] == 'C') result = '>';
                        else if (seq[1] == 'A') result = '^';
                        else if (seq[1] == 'B') result = 'v';
                    }
                }
            } else {
                result = ch;
            }
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios);
    return result;
#endif
}
