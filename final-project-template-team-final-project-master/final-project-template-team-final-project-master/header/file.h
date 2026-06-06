#ifndef BASEFILE_H
#define BASEFILE_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// base file class; inherited by songfile and userfile.
class File {
    public:
        File() {};
        File(const string& filename);
        ~File();
        bool isEmpty();
    protected:
        string filename;
        fstream fs;
};

#endif

