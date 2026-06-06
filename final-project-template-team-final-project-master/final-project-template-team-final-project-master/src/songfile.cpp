#include "../header/songfile.h"

Song SongFile::loadSong(const string& title) {
    string line;
    fs.clear();
    fs.seekg(0);
    getline(fs, line);

    while (getline(fs, line)) { // The element in csv now are surrending by quotes, making it not cause collision to the comma in original elment.
        stringstream ss(line);
        string ti, ar, al, g1, g2, tm;
        vector<string*> vars = {&ti, &ar, &al, &g1, &g2, &tm};

       readSong(ss, vars);

        if (ti == title) {
            cout << "Loaded song: " << ti << endl;
            return Song(ti, ar, al, g1, g2, tm);
        }
    }
    return Song("FAILURE", "","","","","");
}

Song SongFile::loadRandom() {
    vector<string> lines;
    string line;
    fs.clear();
    fs.seekg(0);

    getline(fs, line); // Skip the header row

    while (getline(fs, line)) {
        lines.push_back(line);
    }

    if (lines.empty()) {
        cerr << "No songs available in the database." << endl;
        return Song("FAILURE", "","","","","");
    }

    srand(static_cast<unsigned>(time(0)));  // Seed the random number generator
    int randomIndex = rand() % lines.size();  // Generate a random index

    stringstream ss(lines[randomIndex]); // Process the randomly selected line
    string ti, ar, al, g1, g2, tm;
    vector<string*> vars = {&ti, &ar, &al, &g1, &g2, &tm};

    readSong(ss, vars);

    cout << "Randomly added song: " << ti << endl;
    return Song(ti, ar, al, g1, g2, tm);
}

SongList SongFile::loadList() {
    string line;
    SongList songs;
    fs.clear();
    fs.seekg(0);
    getline(fs, line);

    while (getline(fs, line)) { // The element in csv now are surrending by quotes, making it not cause collision to the comma in original elment.
        stringstream ss(line);
        string ti, ar, al, g1, g2, tm;
        vector<string*> vars = {&ti, &ar, &al, &g1, &g2, &tm};

        readSong(ss, vars);
        songs.addSong(ti,ar,al,g1,g2,tm);
    }
    return songs;
}

void SongFile::saveList(const SongList& songs) {
    fs.close();
    fs.open(filename,ios::out);
    fs << "title,artist,album,genre_1,genre_2,time\n";

    // Write each song in the list to the CSV
    for (const Song& song : songs.getList()) {
        fs << "\"" << song.title << "\","
             << "\"" << song.artist << "\","
             << "\"" << song.album << "\","
             << "\"" << song.genre_1 << "\","
             << "\"" << song.genre_2 << "\","
             << song.time << "\n";
    }

    cout << "Song list saved to " << filename << endl;
}

void readSong(stringstream& ss, vector<string*>& vars) {
    string tmp, tmp2;
    for(int i = 0; i < vars.size(); i++) {
        getline(ss, tmp, ',');
        if (tmp.front() == '"') {
            while (tmp.back() != '"') {
                getline(ss, tmp2, ',');
                tmp += "," + tmp2;
            }
        tmp = tmp.substr(1, tmp.size() - 2); // Remove surrounding quotes
        }
        *vars.at(i) = tmp;
    }
}