#include "../header/userFavorites.h"
#include <map>
#include <algorithm>
#include <fstream>
#include <sstream>

//Constructor that load songs from .csv file.
UserFavorites::UserFavorites(const std::string& filePath) {
    SongFile sf(filePath);
    list = sf.loadList().getList();
    findFavorites();
}

//Another constructor that accepts a vector of songs
UserFavorites::UserFavorites(const SongList& userSongs) {
    list = userSongs.getList();
    findFavorites();
}

void UserFavorites::findFavorites() {
    std::map<std::string, int> artistCount;
    std::map<std::string, int> albumCount;
    std::map<std::string, int> genre1Count;
    std::map<std::string, int> genre2Count;
    std::map<std::string, int> timeCount;

    for (const Song& song : list) {
        artistCount[song.artist]++;
        albumCount[song.album]++;
        genre1Count[song.genre_1]++;
        genre2Count[song.genre_2]++;
        timeCount[song.time]++;
    }

    if (!artistCount.empty()) {
        favoriteArtist = std::max_element(artistCount.begin(), artistCount.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
            })->first;
    }

    if (!albumCount.empty()) {
        favoriteAlbum = std::max_element(albumCount.begin(), albumCount.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
            })->first;
    }

    if (!genre1Count.empty()) {
        favoriteGenre1 = std::max_element(genre1Count.begin(), genre1Count.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
            })->first;
    }

    if (!genre2Count.empty()) {
        favoriteGenre2 = std::max_element(genre2Count.begin(), genre2Count.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
            })->first;
    }

    if (!timeCount.empty()) {
        favoriteTime = std::max_element(timeCount.begin(), timeCount.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
            })->first;
    }
}

//Getters.
std::string UserFavorites::getFavoriteArtist() const {
    return favoriteArtist;
}

std::string UserFavorites::getFavoriteAlbum() const {
    return favoriteAlbum;
}

std::string UserFavorites::getFavoriteGenre1() const {
    return favoriteGenre1;
}

std::string UserFavorites::getFavoriteGenre2() const {
    return favoriteGenre2;
}

std::string UserFavorites::getFavoriteTime() const {
    return favoriteTime;
}

void UserFavorites::showUserFavorites() const {
    std::cout << "Favorite Artist: " << getFavoriteArtist() << std::endl;
    std::cout << "Favorite Album: " << getFavoriteAlbum() << std::endl;
    std::cout << "Favorite Genre 1: " << getFavoriteGenre1() << std::endl;
    std::cout << "Favorite Genre 2: " << getFavoriteGenre2() << std::endl;
    std::cout << "Favorite Time: " << getFavoriteTime() << std::endl;
}