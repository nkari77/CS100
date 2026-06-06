#ifndef RANDOMRECOMMEND_H
#define RANDOMRECOMMEND_H

#include <vector>
#include <string>
#include <unordered_set>
#include "songlist.h"

class RandomRecommend {
private:

    std::vector<Song> allSongs; // Store all songs loaded from Songs.csv
    std::unordered_set<int> recommendedSongs; // Store the indices of already recommended songs

    void loadSongsFromCSV(const std::string& filename);
    int getRandomSongIndex(const std::string& attribute, const std::string& value);

public:
    RandomRecommend(const std::string& filename);

    void recommendByArtist(const std::string& artist);
    void recommendByAlbum(const std::string& album);
    void recommendByGenre1(const std::string& genre_1);
    void recommendByGenre2(const std::string& genre_2);
    void recommendByTime(const std::string& time);
};

#endif // RANDOMRECOMMEND_H
