#include "PlaylistViewState.h"

#include "Song.h"

#include <algorithm>
#include <cctype>

namespace {
std::string toLower(std::string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool containsPhrase(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) {
        return true;
    }
    return toLower(haystack).find(toLower(needle)) != std::string::npos;
}
} // namespace

PlaylistViewState::PlaylistViewState() { reset(); }

void PlaylistViewState::reset() {
    sortCriterion = SortCriterion::NONE;
    searchQuery.clear();
    filterArtist.clear();
    filterAlbum.clear();
}

SortCriterion PlaylistViewState::getSortCriterion() const { return sortCriterion; }

void PlaylistViewState::setSortCriterion(SortCriterion criterion) { sortCriterion = criterion; }

const std::string& PlaylistViewState::getSearchQuery() const { return searchQuery; }

void PlaylistViewState::setSearchQuery(const std::string& query) { searchQuery = query; }

const std::string& PlaylistViewState::getFilterArtist() const { return filterArtist; }

void PlaylistViewState::setFilterArtist(const std::string& artist) {
    filterArtist = artist;
    filterAlbum.clear();
}

const std::string& PlaylistViewState::getFilterAlbum() const { return filterAlbum; }

void PlaylistViewState::setFilterAlbum(const std::string& album) {
    filterAlbum = album;
    filterArtist.clear();
}

bool PlaylistViewState::hasActiveFilter() const {
    return !filterArtist.empty() || !filterAlbum.empty() || !searchQuery.empty() ||
           sortCriterion != SortCriterion::NONE;
}

std::vector<Song*> PlaylistViewState::applyTo(const std::vector<Song*>& source) const {
    std::vector<Song*> result;

    for (Song* song : source) {
        if (!song) {
            continue;
        }

        if (!filterArtist.empty() && song->getArtist() != filterArtist) {
            continue;
        }
        if (!filterAlbum.empty() && song->getAlbum() != filterAlbum) {
            continue;
        }
        if (!searchQuery.empty()) {
            if (!containsPhrase(song->getTitle(), searchQuery) &&
                !containsPhrase(song->getArtist(), searchQuery) &&
                !containsPhrase(song->getAlbum(), searchQuery)) {
                continue;
            }
        }

        result.push_back(song);
    }

    switch (sortCriterion) {
    case SortCriterion::TITLE:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getTitle() < b->getTitle();
        });
        break;
    case SortCriterion::ARTIST:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getArtist() < b->getArtist();
        });
        break;
    case SortCriterion::ALBUM:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getAlbum() < b->getAlbum();
        });
        break;
    case SortCriterion::YEAR_ASC:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getYear() < b->getYear();
        });
        break;
    case SortCriterion::YEAR_DESC:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getYear() > b->getYear();
        });
        break;
    case SortCriterion::DURATION:
        std::sort(result.begin(), result.end(), [](Song* a, Song* b) {
            return a->getDuration() < b->getDuration();
        });
        break;
    case SortCriterion::NONE:
    default:
        break;
    }

    return result;
}
