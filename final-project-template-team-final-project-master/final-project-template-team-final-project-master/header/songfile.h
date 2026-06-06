#ifndef SONGFILE_H
#define SONGFILE_H

#include "file.h"
#include "songlist.h"

#include <cstdlib>

class SongFile : public File {
    public:
        SongFile(const string& filename) : File(filename) {}
        Song loadSong(const string& title); // returns song from file given title.
        Song loadRandom();  // returns random song from file.
        SongList loadList(); // returns songlist from songs in file.
        void saveList(const SongList&); // saves list to file.
};
void readSong(stringstream& ss, vector<string*>& vars); // helper function to read songs from csv.

#endif
