#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <string>

class InputHandler {
public:
    static int readMenuChoice(int minValue, int maxValue);
    static int readInteger();
    static std::string readLine();
    static char readKey();
    // Returns '\0' if no key is available (non-blocking). On Windows maps arrow keys to '<' and '>' for left/right.
    static char readKeyImmediate();
};

#endif
