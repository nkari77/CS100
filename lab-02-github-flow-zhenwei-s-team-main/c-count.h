#include <iostream>
#include <string>
#include <sstream>

// count function should go here 

int count (const std::string& input){
    std::stringstream ss(input);
    std::string word;
    int wordCount = 0;

    while (ss >> word) {
        ++wordCount;
    }
    return wordCount;

}


