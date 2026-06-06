#include "../header/findSimilarity.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>

FindSimilarity::FindSimilarity(const UserFavorites& userFavorites) {
    favoriteArtist = userFavorites.getFavoriteArtist();
    favoriteAlbum = userFavorites.getFavoriteAlbum();
    favoriteGenre1 = userFavorites.getFavoriteGenre1();
    favoriteGenre2 = userFavorites.getFavoriteGenre2();
    favoriteTime = userFavorites.getFavoriteTime();

    addedsongs = userFavorites;
    loadSongsFromCSV("Songs.csv");
}

void FindSimilarity::loadSongsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;

    std::string ti, ar, al, g1, g2, tm;
    vector<std::string*> vars = {&ti, &ar, &al, &g1, &g2, &tm};
    vector<Song> v = addedsongs.getList();
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        readSong(ss, vars);
        int score = 0;
        Song s(ti,ar,al,g1,g2,tm);
        if (ar == favoriteArtist) score += 20 + (std::rand() % 10 - 5);
        if (al == favoriteAlbum) score += 20 + (std::rand() % 10 - 5);
        if (g1 == favoriteGenre1) score += 10 + (std::rand() % 10 - 5);
        if (g2 == favoriteGenre2) score += 30 + (std::rand() % 10 - 5);
        if (tm == favoriteTime) score += 20 + (std::rand() % 10 - 5);
        if (score > 0 && std::find(v.begin(), v.end(), s) != v.end()) {score = -100;}

        songRatings.push_back(std::make_pair(ti,score));
    }
    std::sort(songRatings.begin(),songRatings.end(),compareSongs);
}

void FindSimilarity::updateFavorites(SongList &songs) {
    UserFavorites uf(songs);
    *this = FindSimilarity(uf);
}

bool compareSongs(const std::pair<std::string,int>& a, const std::pair<std::string,int>& b) {
    return a.second > b.second;
}

// print the user's favorite attributes, for testing.
void FindSimilarity::printUserFavorites() const {
    std::cout << "Favorite Title: " << favoriteTitle << std::endl;
    std::cout << "Favorite Artist: " << favoriteArtist << std::endl;
    std::cout << "Favorite Album: " << favoriteAlbum << std::endl;
    std::cout << "Favorite Genre 1: " << favoriteGenre1 << std::endl;
    std::cout << "Favorite Genre 2: " << favoriteGenre2 << std::endl;
    std::cout << "Favorite Time: " << favoriteTime << std::endl;
}

void FindSimilarity::findMostSimilar() {
    return;
}

//show the recommended song
int FindSimilarity::showRecommend(bool showTen) {
    std::cout << "Top 10 Songs you might like:" << std::endl;
    if(showTen == true){
    for (int i = 0; i < 10; ++i) {
        std::string title = songRatings.at(i).first;
        double similarityPercentage = static_cast<double>(songRatings.at(i).second); // Calculate the percentage

        std::cout << "Song " << i + 1 << ": " << title 
                  << " (Recommendation: " << similarityPercentage << "% )" << std::endl;
    }
    return 0;
    }

    if (showTen == false) {
            int randomindex = std::rand() % 20;
            std::string title = songRatings.at(randomindex).first;
            double similarityPercentage = static_cast<double>(songRatings.at(randomindex).second); // Calculate the percentage
            
            SongFile sf("Songs.csv");
            Song song = sf.loadSong(title);

            std::cout << "\nRecommended Song: " << randomindex + 1 << std::endl;
            std::cout << "Title: " << song.title << std::endl;
            std::cout << "Artist: " << song.artist << std::endl;
            std::cout << "Album: " << song.album << std::endl;
            std::cout << "Genre 1: " << song.genre_1 << std::endl;
            std::cout << "Genre 2: " << song.genre_2 << std::endl;
            std::cout << "Time: " << song.time << std::endl;
            std::cout << "Recommendation: " << similarityPercentage << "%" << std::endl; // Display percentage
            std::cout << "------------------------------------------------" << std::endl;
            std::cout << std::endl;

            songRatings.at(randomindex).second = -100;
            std::sort(songRatings.begin(),songRatings.end(),compareSongs);
            return randomindex;
    }
        std::cout << "No more songs to recommend." << std::endl;
        return -1;
}