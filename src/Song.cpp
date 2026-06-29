#include "Song.h"

Song::Song()
    : year(0), duration(0), playCount(0), favorite(false) {}

Song::Song(const std::string& title,
           const std::string& artist,
           const std::string& album,
           const std::string& genre,
           int year,
           int duration,
           const std::string& filePath)
    : title(title),
      artist(artist),
      album(album),
      genre(genre),
      year(year),
      duration(duration),
      filePath(filePath),
      playCount(0),
      favorite(false) {}

std::string Song::getTitle() const { return title; }
std::string Song::getArtist() const { return artist; }
std::string Song::getAlbum() const { return album; }
std::string Song::getGenre() const { return genre; }
int Song::getYear() const { return year; }
int Song::getDuration() const { return duration; }
std::string Song::getFilePath() const { return filePath; }
int Song::getPlayCount() const { return playCount; }
bool Song::isFavorite() const { return favorite; }

void Song::setTitle(const std::string& value) { title = value; }
void Song::setArtist(const std::string& value) { artist = value; }
void Song::setAlbum(const std::string& value) { album = value; }
void Song::setGenre(const std::string& value) { genre = value; }
void Song::setYear(int value) { year = value; }
void Song::setDuration(int value) { duration = value; }
void Song::setFilePath(const std::string& value) { filePath = value; }
void Song::incrementPlayCount() { ++playCount; }
void Song::setPlayCount(int value) { playCount = value; }
void Song::setFavorite(bool value) { favorite = value; }
