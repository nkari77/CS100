#ifndef USER_FAVORITES_H
#define USER_FAVORITES_H

#include <vector>
#include <string>
#include "songfile.h" 

class UserFavorites : public SongList{
public:
    UserFavorites(const std::string& filePath);
    // Although we mostly just load the songs form user's playlist csv, still create a constructor that accepts vector of songs for testing.
    UserFavorites(const SongList& userSongs); 

    std::string getFavoriteArtist() const;
    std::string getFavoriteAlbum() const;
    std::string getFavoriteGenre1() const;
    std::string getFavoriteGenre2() const;
    std::string getFavoriteTime() const;
    //print user's favorite atrributes.
    void showUserFavorites() const;

private:

    std::string favoriteArtist;
    std::string favoriteAlbum;
    std::string favoriteGenre1;
    std::string favoriteGenre2;
    std::string favoriteTime;

    // Helper method to determine favorite attributes.
    void findFavorites();
};

#endif