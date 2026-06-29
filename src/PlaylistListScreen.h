#ifndef PLAYLISTLISTSCREEN_H
#define PLAYLISTLISTSCREEN_H

#include "Screen.h"

class Application;

class PlaylistListScreen : public Screen {
private:
    Application& app;

public:
    explicit PlaylistListScreen(Application& application);

    void render() override;
};

#endif
