#ifndef MAINMENUSCREEN_H
#define MAINMENUSCREEN_H

#include "Screen.h"

class Application;

class MainMenuScreen : public Screen {
private:
    Application& app;

public:
    explicit MainMenuScreen(Application& application);

    void render() override;
};

#endif
