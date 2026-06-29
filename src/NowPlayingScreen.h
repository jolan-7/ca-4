#ifndef NOWPLAYINGSCREEN_H
#define NOWPLAYINGSCREEN_H

#include "Screen.h"

class Application;

class NowPlayingScreen : public Screen {
private:
    Application& app;

public:
    explicit NowPlayingScreen(Application& application);

    void render() override;
};

#endif
