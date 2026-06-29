#ifndef ADDSONGSSCREEN_H
#define ADDSONGSSCREEN_H

class Application;

class AddSongScreen {
private:
    Application& app;

public:
    explicit AddSongScreen(Application& application);

    void render();
};

#endif
