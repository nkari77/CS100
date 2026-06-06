#ifndef USERFILE_H
#define USERFILE_H

#include "file.h"

#include <vector>

class UserFile : public File {
    public:
        UserFile(const string& filename) : File(filename) {}
        void saveUsers(const vector<string> &);
        vector<string> loadUsers();
};

#endif