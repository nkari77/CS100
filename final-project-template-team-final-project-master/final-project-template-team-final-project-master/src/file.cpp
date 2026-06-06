#include "../header/file.h"

File::File(const string& filename) {
    this->filename = filename;
    fs.open(filename,ios::out|ios::in|ios::app);
    if(fs.fail()) {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }
}

File::~File() {
    fs.close();
}

bool File::isEmpty() {
    fs.clear();
    return !fs.seekg(0,ios::end).tellg();
}