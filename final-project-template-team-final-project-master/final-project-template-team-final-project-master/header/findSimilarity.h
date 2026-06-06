#ifndef FINDSIMILARITY_H
#define FINDSIMILARITY_H

#include "userFavorites.h"
#include <vector>
#include <string>
#include <unordered_set>

class FindSimilarity {
private:
    std::string favoriteArtist;
    std::string favoriteAlbum;
    std::string favoriteGenre1;
    std::string favoriteGenre2;
    std::string favoriteTime;
    std::string favoriteTitle = "UserFavoriteAttributes"; // Initialize with default value

    std::vector<std::pair<std::string, int>> songRatings;
    SongList addedsongs;

    void loadSongsFromCSV(const std::string& filename);
    std::string allsongsfile = "Songs.csv";

public:
    FindSimilarity(const UserFavorites& userFavorites);
    void updateFavorites(SongList &);
    void printUserFavorites() const;
    void findMostSimilar(); // Find the most similar song and store its row number
    int showRecommend(bool showTen); // Show the song in the recorded row number
    std::vector<std::pair<std::string, int>>& getRatings() {return songRatings;}
};
// sort helper
bool compareSongs(const std::pair<std::string,int>& a, const std::pair<std::string,int>& b);

#endif // FINDSIMILARITY_H