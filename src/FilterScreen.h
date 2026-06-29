#ifndef FILTERSCREEN_H
#define FILTERSCREEN_H

#include "Screen.h"

class Application;

class FilterScreen : public Screen {
private:
    Application& app;

    void renderArtistFilter();
    void renderAlbumFilter();

public:
    explicit FilterScreen(Application& application);

    void render() override;
};

#endif
