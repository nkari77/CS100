#include "../header/randomRecommend.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>

// Constructor: Load songs from Songs.csv
RandomRecommend::RandomRecommend(const std::string& filename) {
    loadSongsFromCSV(filename);
}

void RandomRecommend::loadSongsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Song song;
        std::getline(ss, song.title, ',');
        std::getline(ss, song.artist, ',');
        std::getline(ss, song.album, ',');
        std::getline(ss, song.genre_1, ',');
        std::getline(ss, song.genre_2, ',');
        std::getline(ss, song.time, ',');
        allSongs.push_back(song);
    }
}

int RandomRecommend::getRandomSongIndex(const std::string& attribute, const std::string& value) {
    std::vector<int> matchingSongs;

    for (int i = 0; i < allSongs.size(); ++i) {
        const auto& song = allSongs[i];

        if (attribute == "artist" && song.artist == value) {
            matchingSongs.push_back(i);
        } else if (attribute == "album" && song.album == value) {
            matchingSongs.push_back(i);
        } else if (attribute == "genre_2" && song.genre_2 == value) {
            matchingSongs.push_back(i);
        }
    }


    matchingSongs.erase(std::remove_if(matchingSongs.begin(), matchingSongs.end(),
        [this](int index) {
            return std::find(recommendedSongs.begin(), recommendedSongs.end(), index) != recommendedSongs.end();
        }), matchingSongs.end());

    if (matchingSongs.empty()) {
        return -1; 
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, matchingSongs.size() - 1);

    int selectedSongIndex = matchingSongs[dis(gen)];
    recommendedSongs.insert(selectedSongIndex);
    return selectedSongIndex;
}

void RandomRecommend::recommendByArtist(const std::string& artist) {
    bool found = false;
    std::string lowerArtist = artist;
    std::transform(lowerArtist.begin(), lowerArtist.end(), lowerArtist.begin(), ::tolower);

    for (int i = 0; i < allSongs.size(); ++i) {
        std::string songArtist = allSongs[i].artist;
        std::transform(songArtist.begin(), songArtist.end(), songArtist.begin(), ::tolower);

        if (songArtist == lowerArtist && recommendedSongs.find(i) == recommendedSongs.end()) {
            std::cout << "Recommended Song:" << std::endl;
            std::cout << "Title: " << allSongs[i].title << std::endl;
            std::cout << "Artist: " << allSongs[i].artist << std::endl;
            std::cout << "Album: " << allSongs[i].album << std::endl;
            std::cout << "Genre 1: " << allSongs[i].genre_1 << std::endl;
            std::cout << "Genre 2: " << allSongs[i].genre_2 << std::endl;
            std::cout << "Time: " << allSongs[i].time << std::endl;

            recommendedSongs.insert(i);
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No more songs with the same artist!" << std::endl;
    }
}


void RandomRecommend::recommendByAlbum(const std::string& album) {
    bool found = false;
    std::string lowerAlbum = album;
    std::transform(lowerAlbum.begin(), lowerAlbum.end(), lowerAlbum.begin(), ::tolower);

    for (int i = 0; i < allSongs.size(); ++i) {
        std::string songAlbum = allSongs[i].album;
        std::transform(songAlbum.begin(), songAlbum.end(), songAlbum.begin(), ::tolower);

        // Check if this song has already been recommended
        if (songAlbum == lowerAlbum && recommendedSongs.find(i) == recommendedSongs.end()) {
            std::cout << "Recommended Song:" << std::endl;
            std::cout << "Title: " << allSongs[i].title << std::endl;
            std::cout << "Artist: " << allSongs[i].artist << std::endl;
            std::cout << "Album: " << allSongs[i].album << std::endl;
            std::cout << "Genre 1: " << allSongs[i].genre_1 << std::endl;
            std::cout << "Genre 2: " << allSongs[i].genre_2 << std::endl;
            std::cout << "Time: " << allSongs[i].time << std::endl;

            recommendedSongs.insert(i); // Mark this song as recommended
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No more songs with the same album!" << std::endl;
    }
}


void RandomRecommend::recommendByGenre2(const std::string& genre2) {
    bool found = false;
    std::string lowerGenre2 = genre2;
    std::transform(lowerGenre2.begin(), lowerGenre2.end(), lowerGenre2.begin(), ::tolower);

    for (int i = 0; i < allSongs.size(); ++i) {
        std::string songGenre2 = allSongs[i].genre_2;
        std::transform(songGenre2.begin(), songGenre2.end(), songGenre2.begin(), ::tolower);

        // Check if this song has already been recommended
        if (songGenre2 == lowerGenre2 && recommendedSongs.find(i) == recommendedSongs.end()) {
            std::cout << "Recommended Song:" << std::endl;
            std::cout << "Title: " << allSongs[i].title << std::endl;
            std::cout << "Artist: " << allSongs[i].artist << std::endl;
            std::cout << "Album: " << allSongs[i].album << std::endl;
            std::cout << "Genre 1: " << allSongs[i].genre_1 << std::endl;
            std::cout << "Genre 2: " << allSongs[i].genre_2 << std::endl;
            std::cout << "Time: " << allSongs[i].time << std::endl;

            recommendedSongs.insert(i); // Mark this song as recommended
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No more songs with the same genre!" << std::endl;
    }
}

void RandomRecommend::recommendByGenre1(const std::string& genre_1) {
    bool found = false;
    std::string lowerGenre1 = genre_1;
    std::transform(lowerGenre1.begin(), lowerGenre1.end(), lowerGenre1.begin(), ::tolower);

    for (int i = 0; i < allSongs.size(); ++i) {
        std::string songGenre1 = allSongs[i].genre_1;
        std::transform(songGenre1.begin(), songGenre1.end(), songGenre1.begin(), ::tolower);

        if (songGenre1 == lowerGenre1 && recommendedSongs.find(i) == recommendedSongs.end()) {
            std::cout << "Recommended Song:" << std::endl;
            std::cout << "Title: " << allSongs[i].title << std::endl;
            std::cout << "Artist: " << allSongs[i].artist << std::endl;
            std::cout << "Album: " << allSongs[i].album << std::endl;
            std::cout << "Genre 1: " << allSongs[i].genre_1 << std::endl;
            std::cout << "Genre 2: " << allSongs[i].genre_2 << std::endl;
            std::cout << "Time: " << allSongs[i].time << std::endl;

            recommendedSongs.insert(i);
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No more songs with the same genre!" << std::endl;
    }
}


void RandomRecommend::recommendByTime(const std::string& userInputTime) {
    bool found = false;
    std::string lowerInputTime = userInputTime;
    
    std::transform(lowerInputTime.begin(), lowerInputTime.end(), lowerInputTime.begin(), ::tolower);
    lowerInputTime.erase(0, lowerInputTime.find_first_not_of(" \t\n\r"));
    lowerInputTime.erase(lowerInputTime.find_last_not_of(" \t\n\r") + 1);

    for (int i = 0; i < allSongs.size(); ++i) {
        std::string songTime = allSongs[i].time;

        std::transform(songTime.begin(), songTime.end(), songTime.begin(), ::tolower);
        songTime.erase(0, songTime.find_first_not_of(" \t\n\r"));
        songTime.erase(songTime.find_last_not_of(" \t\n\r") + 1);

        if (songTime == lowerInputTime && recommendedSongs.find(i) == recommendedSongs.end()) {
            std::cout << "Recommended Song:" << std::endl;
            std::cout << "Title: " << allSongs[i].title << std::endl;
            std::cout << "Artist: " << allSongs[i].artist << std::endl;
            std::cout << "Album: " << allSongs[i].album << std::endl;
            std::cout << "Genre 1: " << allSongs[i].genre_1 << std::endl;
            std::cout << "Genre 2: " << allSongs[i].genre_2 << std::endl;
            std::cout << "Time: " << allSongs[i].time << std::endl;

            recommendedSongs.insert(i);
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No more songs with the same time!" << std::endl;
    }
}

