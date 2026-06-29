#ifndef PLAYLISTVIEWSCREEN_H
#define PLAYLISTVIEWSCREEN_H

#include <vector>

#include "Screen.h"

class Application;

class PlaylistViewScreen : public Screen {
private:
    Application& app;

    void renderSortSubmenu();
    void renderSongTable(const std::vector<class Song*>& songs);

public:
    explicit PlaylistViewScreen(Application& application);

    void render() override;
};

#endif
