cmake_minimum_required(VERSION 3.10)

project(SongList)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(src/header)
ADD_SUBDIRECTORY(googletest)

# Add the executable
add_executable(SongList 
    src/main.cpp 
    src/songlist.cpp 
    src/songfile.cpp 
    src/userfile.cpp
    src/file.cpp
    src/userFavorites.cpp
    src/findSimilarity.cpp
    src/randomRecommend.cpp
)

add_executable(test 
    src/test.cpp 
    src/songlist.cpp 
    src/songfile.cpp 
    src/userfile.cpp
    src/file.cpp
    src/userFavorites.cpp
    src/findSimilarity.cpp
    src/randomRecommend.cpp
)

TARGET_LINK_LIBRARIES(test gmock gtest gtest_main)