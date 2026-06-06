#include "../header/songlist.h"

SongList::SongList(const SongList& cpy) {
    list = cpy.list;
}

SongList::~SongList() {
    list.clear();
}

SongList& SongList::operator=(const SongList& rhs) {
    if(this == &rhs)
        return *this;
    list = rhs.list;
    return *this;
}

bool SongList::operator==(const SongList& rhs) const {
    return list == rhs.list;
}

void SongList::addSong(string ti, string ar, string al, string g1, string g2, string tm) { //add a song customize by the user.
    list.push_back(Song(ti, ar, al, g1, g2,tm));
}

void SongList::addSong(const Song& s) { //add a song customize by the user.
    list.push_back(s);
}

void SongList::removeSong(const string& title) {
    for(int i = 0; i < list.size(); i++) {
        if(title == list.at(i).title) {
            list.erase(list.begin()+i);
        }
    }
}

void SongList::printList() const{
    if (list.empty()) {
        cout << "The song list is empty." << endl;
        return;
    }

    for (size_t i = 0; i < list.size(); i++) { 
        cout << "Song " << i + 1 << ": " << endl; 
        cout << "Title: " << list[i].title << endl;
        cout << "Artist: " << list[i].artist << endl;
        cout << "Album: " << list[i].album << endl;
        cout << "Genre 1: " << list[i].genre_1 << endl;
        cout << "Genre 2: " << list[i].genre_2 << endl;
        cout << "Time: " << list[i].time << endl;
        cout << endl;
    }
}

const vector<Song>& SongList::getList() const{
    return list;
}