#include "../header/userfile.h"

void UserFile::saveUsers(const vector<string> &users) {
    fs.close();
    fs.open(filename,ios::out);

    for (const string& s : users) {
        fs << s << endl;
    }
}

vector<string> UserFile::loadUsers() {
    fs.clear();
    fs.seekg(0);
    string user;
    vector<string> userlist;
    while(getline(fs, user)) {
        userlist.push_back(user);
    }
    return userlist;
}
