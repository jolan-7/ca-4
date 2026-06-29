#ifndef SONG_H
#define SONG_H

#include <string>

class Song {
private:
    std::string title;
    std::string artist;
    std::string album;
    std::string genre;
    int year;
    int duration; // seconds
    std::string filePath;
    int playCount;
    bool favorite;

public:
    Song();
    Song(const std::string& title,
         const std::string& artist,
         const std::string& album,
         const std::string& genre,
         int year,
         int duration,
         const std::string& filePath);

    std::string getTitle() const;
    std::string getArtist() const;
    std::string getAlbum() const;
    std::string getGenre() const;
    int getYear() const;
    int getDuration() const;
    std::string getFilePath() const;
    int getPlayCount() const;
    bool isFavorite() const;

    void setTitle(const std::string& value);
    void setArtist(const std::string& value);
    void setAlbum(const std::string& value);
    void setGenre(const std::string& value);
    void setYear(int value);
    void setDuration(int value);
    void setFilePath(const std::string& value);
    void incrementPlayCount();
    void setPlayCount(int value);
    void setFavorite(bool value);
};

#endif
