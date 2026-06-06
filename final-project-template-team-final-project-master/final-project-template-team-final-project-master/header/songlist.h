#ifndef SONGLIST_H
#define SONGLIST_H

#include <string>
#include <vector>
#include <iostream>

using namespace std;

struct Song { //title, artistm, album, genre_1&2, and time.
    string title;
    string artist;
    string album;
    string genre_1;
    string genre_2;
    string time;

    bool operator==(const Song& rhs) const {return title == rhs.title;}
    Song() {}
    Song(string ti, string ar, string al, string g1, string g2, string tm)
    : title(ti), artist(ar), album(al), genre_1(g1), genre_2(g2), time(tm) {}     
};

class SongList {
    public:
        SongList() {};
        SongList(const SongList& cpy);
        SongList& operator=(const SongList& rhs);
        bool operator==(const SongList& rhs) const;
        ~SongList();
        void addSong(const Song &);
        void addSong(string ti, string ar, string al, string g1, string g2, string tm);
        void removeSong(const string& title);
        const vector<Song>& getList() const;
        void printList() const;

    protected:
        vector<Song> list;
};

#endif
