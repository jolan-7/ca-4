#ifndef BROWSEFILE_SCREEN_H
#define BROWSEFILE_SCREEN_H

#include <string>
#include <vector>

class Application;

struct FileEntry {
    std::string name;
    std::string fullPath;
    bool isDirectory;
};

class BrowseFileScreen {
private:
    Application& app;
    std::vector<FileEntry> entries;

    std::vector<FileEntry> listDirectory(const std::string& path);
    bool isMusicFile(const std::string& filename) const;

public:
    explicit BrowseFileScreen(Application& application);

    void render();
};

#endif
