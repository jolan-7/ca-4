#ifndef PLAYLISTVIEWSTATE_H
#define PLAYLISTVIEWSTATE_H

#include <string>
#include <vector>

class Song;

enum class SortCriterion {
    NONE,
    TITLE,
    ARTIST,
    ALBUM,
    YEAR_ASC,
    YEAR_DESC,
    DURATION
};

class PlaylistViewState {
private:
    SortCriterion sortCriterion;
    std::string searchQuery;
    std::string filterArtist;
    std::string filterAlbum;

public:
    PlaylistViewState();

    void reset();

    SortCriterion getSortCriterion() const;
    void setSortCriterion(SortCriterion criterion);

    const std::string& getSearchQuery() const;
    void setSearchQuery(const std::string& query);

    const std::string& getFilterArtist() const;
    void setFilterArtist(const std::string& artist);

    const std::string& getFilterAlbum() const;
    void setFilterAlbum(const std::string& album);

    bool hasActiveFilter() const;

    std::vector<Song*> applyTo(const std::vector<Song*>& source) const;
};

#endif
