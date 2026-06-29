#ifndef SETTINGSSCREEN_H
#define SETTINGSSCREEN_H

#include "Screen.h"

class Application;

class SettingsScreen : public Screen {
private:
    Application& app;

public:
    explicit SettingsScreen(Application& application);

    void render() override;
};

#endif
