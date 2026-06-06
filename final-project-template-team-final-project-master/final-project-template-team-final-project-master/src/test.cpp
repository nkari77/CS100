#include "../header/songfile.h"
#include "../header/songlist.h"
#include "../header/userfile.h"
#include "../header/userFavorites.h"
#include "../header/findSimilarity.h"

#include "gtest/gtest.h"
#include "gmock/gmock.h"

TEST(Tests, Test1) {
    SongFile allsongs("Songs.csv");
    EXPECT_EQ("Anne-Marie", allsongs.loadSong("2002").artist);
}

TEST(Tests, Test2) {
    SongFile testsongs("testfiles/testsonglist.csv");
    SongList songs;
    songs.addSong("Secret Love Song (feat. Jason Derulo)","Little Mix,Jason Derulo","Get Weird (Expanded Edition)","pop","uk pop","2010");
    songs.addSong("I LUV IT (feat. Playboi Carti)","Camila Cabello,Playboi Carti","I LUV IT (feat. Playboi Carti)","pop","plugg","2020");
    songs.addSong("Praising You (feat. Fatboy Slim)","Rita Ora,Fatboy Slim","You & I","pop","big beat","2020");
    songs.addSong("Secret Love Song (feat. Jason Derulo)","Little Mix,Jason Derulo","Get Weird (Expanded Edition)","pop","uk pop","2010");
    EXPECT_EQ(songs, testsongs.loadList());
}

TEST(Tests, Test3) {
    UserFile fusers("testfiles/testuserlist.txt");
    vector<string> s = {"AAAA", "bbbb", "cccc", "ddd", "e"};
    EXPECT_EQ(s, fusers.loadUsers());
}

//Test for userFavorites.
TEST(Tests, Test4) {
    // Create a mock vector of songs to simulate a user's song list
    SongList mockSongs;
        mockSongs.addSong(Song("Song1", "Artist1", "Album1", "Genre1", "Genre2", "1990"));
        mockSongs.addSong(Song("Song2", "Artist2", "Album2", "Genre1", "Genre3", "1990"));
        mockSongs.addSong(Song("Song3", "Artist1", "Album1", "Genre2", "Genre3", "2000"));
        mockSongs.addSong(Song("Song4", "Artist1", "Album1", "Genre1", "Genre2", "1990"));

    UserFavorites userFavorites(mockSongs);

    EXPECT_EQ(userFavorites.getFavoriteArtist(), "Artist1");
    EXPECT_EQ(userFavorites.getFavoriteAlbum(), "Album1");
    EXPECT_EQ(userFavorites.getFavoriteGenre1(), "Genre1");
    EXPECT_EQ(userFavorites.getFavoriteGenre2(), "Genre2");
    EXPECT_EQ(userFavorites.getFavoriteTime(), "1990");
}

TEST(Tests, Test5) {
    UserFavorites faves("testfiles/testsonglist.csv");
    FindSimilarity sim(faves);
    EXPECT_EQ(sim.showRecommend(true), 0);
}